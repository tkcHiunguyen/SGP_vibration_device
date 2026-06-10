# Socket.IO OTA Phase 1 (Server Integration)

Tài liệu này mô tả giao thức OTA hiện tại giữa server và firmware ESP trong project này.

Mục tiêu phase 1:
- Server gửi lệnh OTA tối giản qua Socket.IO.
- Thiết bị tự tải firmware từ URL và tự update.
- Server theo dõi tiến trình qua ACK + metadata `version_firmware`.

---

## 1. Event sử dụng

### Server -> Device
- Event: `device:command`

### Device -> Server
- Event ACK command: `device:command:ack`
- Event metadata định kỳ: `device:metadata`
- (không đổi) heartbeat/telemetry vẫn gửi như trước.

Lưu ý quan trọng:
- Firmware **không** phát event riêng kiểu `request_ota` / `ota:check`.
- OTA là luồng **server chủ động**: server gửi `device:command`, thiết bị chỉ phản hồi bằng `device:command:ack` theo `commandId`.

---

## 2. Payload command OTA (server gửi)

Firmware chấp nhận command type:
- `ota`
- `ota_from_url`

Field hợp lệ:
- `commandId` (khuyến nghị bắt buộc để correlate ACK)
- `command` hoặc `type`
- `deviceId` (optional, để target đúng thiết bị)
- `uuid` (optional, để target đúng thiết bị)
- `otaUrl` hoặc `url` (bắt buộc)
- `targetVersion` (optional nhưng nên gửi)

Ví dụ:

```json
{
  "commandId": "cmd-ota-20260413-001",
  "command": "ota",
  "deviceId": "ESP-462F82",
  "uuid": "cc7d1e7d-880b-591e-a030-6288fb3a4714",
  "otaUrl": "https://ota.example.com/firmware/vibration_143242_130426.bin",
  "targetVersion": "1.0.1"
}
```

Lưu ý target:
- Nếu `deviceId` có giá trị và không trùng -> thiết bị bỏ qua command.
- Nếu `uuid` có giá trị và không trùng -> thiết bị bỏ qua command.
- Nếu cả `deviceId` và `uuid` đều rỗng -> command có thể được mọi thiết bị xử lý.

Khuyến nghị:
- Luôn gửi ít nhất `uuid` hoặc `deviceId`.
- Nên gửi cả hai để tránh lỗi target.
- URL OTA phải truy cập được từ **thiết bị ESP**. Không dùng `localhost` / `127.0.0.1` theo góc nhìn server.

---

## 3. ACK từ thiết bị (`device:command:ack`)

Firmware gửi ACK theo tiến trình OTA, payload:

```json
{
  "commandId": "cmd-ota-20260413-001",
  "status": "queued",
  "detail": "ota_command_queued",
  "deviceId": "ESP-462F82",
  "uuid": "cc7d1e7d-880b-591e-a030-6288fb3a4714",
  "version_firmware": "1.0.0"
}
```

`status` có thể là:
- `queued` (đã xếp hàng chạy OTA)
- `busy` (đang bận OTA khác)
- `accepted` (bắt đầu xử lý OTA)
- `downloading` (đang tải file)
- `updating` (đang flash)
- `success` (`detail=reboot_pending`)
- `failed` (xem `detail`)
- `skipped` (`detail=version_already_current`)

`detail` lỗi có thể gặp:
- `wifi_disconnected`
- `ota_url_unreachable_from_device`
- `ota_tls_client_alloc_failed`
- `ota_http_begin_failed`
- `ota_http_<code>` (ví dụ `ota_http_404`)
- `update_begin_failed`
- `ota_stream_failed`
- `update_write_failed`
- `update_finalize_failed`

Lưu ý:
- Nếu `commandId` rỗng, firmware không emit ACK.
- Khi target mismatch, firmware bỏ qua command và không ACK.

---

## 4. Metadata có `version_firmware`

Firmware đã bổ sung `version_firmware` trong event `device:metadata`:

```json
{
  "firmware": "ESP-462F82",
  "version_firmware": "1.0.1",
  "sensorVersion": "1.1.0",
  "site": "s9-site-1774410483072",
  "zone": "rollout",
  "uuid": "cc7d1e7d-880b-591e-a030-6288fb3a4714",
  "deviceId": "ESP-462F82",
  "ip": "192.168.7.82"
}
```

Field `version_firmware` lấy từ:
- `include/firmware_version.h`
- macro: `VERSION_FIRMWARE`

---

## 5. Cách server xác nhận update thành công

Luồng khuyến nghị:
1. Server gửi command OTA.
2. Chờ ACK `success` + `detail=reboot_pending`.
3. Thiết bị reboot, reconnect socket.
4. Server chờ `device:metadata` mới từ đúng `uuid/deviceId`.
5. Thành công khi `metadata.version_firmware == targetVersion`.

Timeout gợi ý:
- ACK phase timeout: 2-5 phút tùy mạng và kích thước bin.
- Reconnect+metadata timeout sau `success`: 1-2 phút.

---

## 6. Checklist backend (phase 1)

- Parse event `device:command:ack` và lưu lịch sử theo `commandId`.
- Parse event `device:metadata` và lưu `version_firmware` theo `uuid`.
- Tạo state machine job OTA:
  - `queued -> accepted -> downloading -> updating -> success|failed|skipped`
- Với `success`, chuyển sang trạng thái `await_reboot_confirm` cho đến khi thấy metadata version mới.
- Mark `failed` nếu timeout hoặc nhận ACK `failed`.

---

## 7. Giới hạn hiện tại (phase 1)

- Chưa verify SHA256/CRC file OTA từ server.
- HTTPS đang dùng `setInsecure()` (không pin cert).
- Chưa có campaign wave/rollout logic trong firmware (server tự orchestration).

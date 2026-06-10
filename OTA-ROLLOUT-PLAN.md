# OTA Bulk Rollout Plan (ESP8266 + Socket.IO + Node.js)

## 1) Mục tiêu
- Cho phép server Node.js điều phối cập nhật firmware OTA hàng loạt cho thiết bị ESP8266 đang online qua Socket.IO.
- Đảm bảo cập nhật an toàn, có thể theo dõi trạng thái, có rollback chiến lược, không làm nghẽn hệ thống.

## 2) Hiện trạng
- Firmware hiện tại **chưa thực thi OTA command**; mới chỉ ACK `device:command`.
- Socket.IO đã có kết nối ổn định thiết bị <-> server và có `commandId`.
- Chưa có command type `ota_update` ở server types.

## 3) Kiến trúc đề xuất
- Control plane: Socket.IO
  - Server gửi `device:command` loại `ota_update`.
  - Device trả trạng thái OTA theo từng bước.
- Data plane: HTTP/HTTPS
  - Device tự tải file `.bin` từ `binUrl` (không truyền file bin qua Socket.IO).
- Metadata plane:
  - Server quản lý rollout theo `rolloutId`, `targetVersion`, danh sách device, trạng thái từng thiết bị.

## 4) Contract sự kiện
### 4.1 Server -> Device: `device:command`
```json
{
  "commandId": "cmd-ota-20260408-001",
  "type": "ota_update",
  "payload": {
    "rolloutId": "rollout-2026-04-08-a",
    "version": "1.2.0",
    "binUrl": "https://fw.example.com/esp8266/v1.2.0.bin",
    "sha256": "HEX_SHA256",
    "size": 487424,
    "jitterSec": 120,
    "timeoutSec": 180
  }
}
```

### 4.2 Device -> Server: `device:ota:status`
```json
{
  "commandId": "cmd-ota-20260408-001",
  "rolloutId": "rollout-2026-04-08-a",
  "deviceId": "ESP-462F82",
  "uuid": "xxxx-xxxx",
  "versionFrom": "1.1.0",
  "versionTo": "1.2.0",
  "stage": "accepted|downloading|downloaded|verifying|flashing|rebooting|success|failed",
  "progress": 0,
  "errorCode": "",
  "errorMessage": "",
  "timestamp": "2026-04-08T10:00:00.000Z"
}
```

## 5) Rollout strategy
- Wave 0 (canary): 5% thiết bị.
- Wave 1: 20%.
- Wave 2: 50%.
- Wave 3: 100%.
- Mỗi wave:
  - Giới hạn concurrency (ví dụ 20-50 device cùng lúc).
  - Jitter ngẫu nhiên mỗi device (`0..jitterSec`) để giảm tải server/CDN.
  - Pause tự động nếu fail rate vượt ngưỡng (ví dụ >5%).

## 6) Yêu cầu an toàn bắt buộc
- Có checksum `sha256` và verify trước flash.
- URL firmware nên là signed URL TTL ngắn.
- Timeout + retry có backoff cho download.
- Chỉ cho phép nâng version hợp lệ (chặn downgrade nếu không bật cờ đặc biệt).
- Ghi log đầy đủ theo `commandId` + `rolloutId`.

## 7) Kế hoạch triển khai
### Phase A - Server foundation
- Thêm `ota_update` vào `CommandType`.
- Thêm API tạo rollout (version, target devices, waves).
- Thêm lưu trạng thái OTA per-device/per-rollout.
- Thêm emitter gửi lệnh `device:command` hàng loạt theo wave.

### Phase B - Firmware OTA command
- Parse `device:command` với `type=ota_update`.
- Thực thi download + verify + flash + reboot.
- Phát `device:ota:status` theo stage.
- Chặn chạy song song nhiều OTA command trên cùng thiết bị.

### Phase C - Orchestrator + Observability
- Rollout scheduler theo wave + concurrency + jitter.
- Dashboard trạng thái rollout (success/fail/pending/in-progress).
- Rules auto-pause/abort khi fail rate vượt ngưỡng.

### Phase D - Hardening
- Test mất mạng giữa chừng, reset giữa chừng, thiếu dung lượng, sai checksum.
- Burn-in test nhiều thiết bị đồng thời.
- Chuẩn hóa runbook vận hành và rollback runbook.

## 8) Definition of Done
- Có thể phát hành 1 rollout cho nhóm thiết bị chọn trước.
- Theo dõi realtime được trạng thái OTA từng thiết bị.
- Có canary + auto-pause khi lỗi cao.
- Có báo cáo kết thúc rollout: tổng số thiết bị, thành công, thất bại, timeout.

## 9) Việc để làm sau (khi quay lại)
1. Chốt schema event OTA cuối cùng.
2. Implement server `ota_update` command path.
3. Implement firmware OTA executor.
4. Chạy test với 3-5 thiết bị lab trước khi rollout rộng.

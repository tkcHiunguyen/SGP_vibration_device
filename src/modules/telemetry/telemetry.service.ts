import { z } from 'zod';
import type { TelemetryPayload, TelemetryMessage } from '../../shared/types.js';
import type { TelemetryRepository } from './telemetry.repository.js';
import { DeviceService } from '../device/device.service.js';

const telemetrySchema = z.object({
  vibration: z.number().optional(),
  temperature: z.number().optional(),
}).passthrough();

export class TelemetryService {
  constructor(
    private readonly repository: TelemetryRepository,
    private readonly deviceService: DeviceService,
  ) {}

  ingest(deviceId: string, rawPayload: unknown): TelemetryMessage {
    const payload: TelemetryPayload = telemetrySchema.parse(rawPayload);
    const msg: TelemetryMessage = {
      deviceId,
      payload,
      receivedAt: new Date().toISOString(),
    };

    this.deviceService.heartbeat(deviceId);
    this.repository.setLast(msg);
    return msg;
  }

  getLast(): TelemetryMessage | null {
    return this.repository.getLast();
  }
}

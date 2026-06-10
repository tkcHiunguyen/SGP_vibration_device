import type { CommandType, DeviceCommand } from '../../shared/types.js';
import { DeviceService } from '../device/device.service.js';
import type { CommandRepository } from './command.repository.js';

export class CommandService {
  constructor(
    private readonly deviceService: DeviceService,
    private readonly repository: CommandRepository,
  ) {}

  create(deviceId: string, type: CommandType, payload: Record<string, unknown> = {}): DeviceCommand | null {
    if (!this.deviceService.isConnected(deviceId)) {
      return null;
    }

    const command: DeviceCommand = {
      commandId: `${Date.now()}-${Math.random().toString(36).slice(2, 8)}`,
      type,
      payload,
      sentAt: new Date().toISOString(),
    };

    this.repository.save({
      ...command,
      deviceId,
      status: 'sent',
    });

    return command;
  }

  listRecent(limit = 100) {
    return this.repository.list(limit);
  }
}

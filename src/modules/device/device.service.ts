import type { DeviceRepository } from './device.repository.js';
import type { DeviceSession } from '../../shared/types.js';

export class DeviceService {
  constructor(private readonly repository: DeviceRepository) {}

  connect(deviceId: string, socketId: string): DeviceSession {
    const session: DeviceSession = {
      deviceId,
      socketId,
      connectedAt: new Date().toISOString(),
    };
    this.repository.upsertSession(session);
    return session;
  }

  heartbeat(deviceId: string): void {
    this.repository.touch(deviceId, new Date().toISOString());
  }

  disconnect(deviceId: string, socketId: string): boolean {
    return this.repository.removeIfSocketMatches(deviceId, socketId);
  }

  get(deviceId: string): DeviceSession | null {
    return this.repository.getSession(deviceId);
  }

  list(): DeviceSession[] {
    return this.repository.listSessions();
  }

  isConnected(deviceId: string): boolean {
    return this.repository.isConnected(deviceId);
  }

  countConnected(): number {
    return this.repository.countConnected();
  }
}

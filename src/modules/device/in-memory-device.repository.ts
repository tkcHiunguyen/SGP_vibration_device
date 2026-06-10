import type { DeviceRepository } from './device.repository.js';
import type { DeviceSession } from '../../shared/types.js';

export class InMemoryDeviceRepository implements DeviceRepository {
  private readonly sessions = new Map<string, DeviceSession>();

  upsertSession(session: DeviceSession): void {
    this.sessions.set(session.deviceId, session);
  }

  getSession(deviceId: string): DeviceSession | null {
    return this.sessions.get(deviceId) || null;
  }

  listSessions(): DeviceSession[] {
    return [...this.sessions.values()];
  }

  removeIfSocketMatches(deviceId: string, socketId: string): boolean {
    const found = this.sessions.get(deviceId);
    if (!found || found.socketId !== socketId) {
      return false;
    }
    this.sessions.delete(deviceId);
    return true;
  }

  touch(deviceId: string, isoTime: string): void {
    const found = this.sessions.get(deviceId);
    if (!found) {
      return;
    }
    this.sessions.set(deviceId, {
      ...found,
      connectedAt: isoTime,
    });
  }

  isConnected(deviceId: string): boolean {
    return this.sessions.has(deviceId);
  }

  countConnected(): number {
    return this.sessions.size;
  }
}

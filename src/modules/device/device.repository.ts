import type { DeviceSession } from '../../shared/types.js';

export interface DeviceRepository {
  upsertSession(session: DeviceSession): void;
  getSession(deviceId: string): DeviceSession | null;
  listSessions(): DeviceSession[];
  removeIfSocketMatches(deviceId: string, socketId: string): boolean;
  touch(deviceId: string, isoTime: string): void;
  isConnected(deviceId: string): boolean;
  countConnected(): number;
}

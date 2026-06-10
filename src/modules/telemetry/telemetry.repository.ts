import type { TelemetryMessage } from '../../shared/types.js';

export interface TelemetryRepository {
  setLast(message: TelemetryMessage): void;
  getLast(): TelemetryMessage | null;
}

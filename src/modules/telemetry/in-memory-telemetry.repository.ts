import type { TelemetryRepository } from './telemetry.repository.js';
import type { TelemetryMessage } from '../../shared/types.js';

export class InMemoryTelemetryRepository implements TelemetryRepository {
  private lastMessage: TelemetryMessage | null = null;

  setLast(message: TelemetryMessage): void {
    this.lastMessage = message;
  }

  getLast(): TelemetryMessage | null {
    return this.lastMessage;
  }
}

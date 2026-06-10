import type { CommandRepository } from './command.repository.js';
import type { CommandRecord } from '../../shared/types.js';

export class InMemoryCommandRepository implements CommandRepository {
  private readonly records = new Map<string, CommandRecord>();

  save(record: CommandRecord): void {
    this.records.set(record.commandId, record);
  }

  get(commandId: string): CommandRecord | null {
    return this.records.get(commandId) || null;
  }

  list(limit = 100): CommandRecord[] {
    return [...this.records.values()].slice(-limit).reverse();
  }
}

export type DeviceClientType = 'device' | 'dashboard';

export type TelemetryPayload = {
  vibration?: number;
  temperature?: number;
  [key: string]: unknown;
};

export type TelemetryMessage = {
  deviceId: string;
  receivedAt: string;
  payload: TelemetryPayload;
};

export type DeviceSession = {
  deviceId: string;
  socketId: string;
  connectedAt: string;
};

export type CommandType = 'capture' | 'calibrate' | 'restart' | 'set_config';

export type DeviceCommand = {
  commandId: string;
  type: CommandType;
  payload: Record<string, unknown>;
  sentAt: string;
};

export type CommandStatus = 'sent' | 'acked' | 'timeout';

export type CommandRecord = DeviceCommand & {
  deviceId: string;
  status: CommandStatus;
};

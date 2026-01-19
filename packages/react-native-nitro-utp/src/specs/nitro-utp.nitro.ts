import { type HybridObject } from 'react-native-nitro-modules'

export interface NitroUtpConnectionDriver extends HybridObject<{
  ios: 'c++'
  android: 'c++'
}> {
  connect(port: string, address: string): void
  write(data: ArrayBuffer): void

  onRead: (data: ArrayBuffer) => void
  onDrain: () => void
  onEnd: () => void
  onError: () => void
  onClose: () => void
  onConnect: () => void
}

export interface NitroUtpDriver extends HybridObject<{
  ios: 'c++'
  android: 'c++'
}> {
  bind(port: string, address: string): void
  tick(): void
  setAcceptConnections(a: boolean): void

  onMessage: () => void
  onSend: () => void
  onConnection: (
    port: number,
    address: string,
    conn: NitroUtpConnectionDriver
  ) => void
  onClose: () => void
}

export interface NitroUtp extends HybridObject<{ ios: 'c++'; android: 'c++' }> {
  createDriver(): NitroUtpDriver
  createConnectionDriver(driver: NitroUtpDriver): NitroUtpConnectionDriver
}

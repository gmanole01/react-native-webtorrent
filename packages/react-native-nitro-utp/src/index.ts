import { NitroModules } from 'react-native-nitro-modules'
import type { NitroUtp as NitroUtpSpec } from './specs/nitro-utp.nitro'

const NitroUtp = NitroModules.createHybridObject<NitroUtpSpec>('NitroUtp')

import { EventEmitter } from 'events'
import { Duplex } from 'streamx'
import { Buffer } from 'buffer'

class Connection extends Duplex {
  remoteAddress: any
  remoteFamily: any
  remotePort: any

  _destroyed: any

  _utp: any
  _driver: any
  _connected: any
  _needsConnect: any
  _callback: any
  _writing: any

  constructor(utp, port, address, driver) {
    super()

    this.remoteAddress = address
    this.remoteFamily = 'IPv4'
    this.remotePort = port
    this._destroyed = false

    this._utp = utp
    this._driver = driver || NitroUtp.createConnectionDriver(utp._driver)
    this._connected = false
    this._needsConnect = !driver
    this._callback = null
    this._writing = null

    // set the properties on the connection driver
    this._driver.onRead = (data) => {
      this._onread(data)
    }
    this._driver.onDrain = () => {}
    this._driver.onEnd = () => {}
    this._driver.onError = () => {
      console.log('got onError in JS!!!')
      this.emit('error', new Error('UTP error'))
    }
    this._driver.onClose = () => {}
    this._driver.onConnect = () => {
      this._onconnect()
    }
  }

  _onread(data) {
    if (!this._connected) {
      this._onconnect()
    }

    const buf = Buffer.from(data)

    this.push(buf)
  }

  _onconnect() {
    this._connected = true

    console.log('connected received')

    // @ts-ignore
    this.emit('connect')
  }

  _connect(port, ip) {
    if (this._destroyed) {
      return
    }

    this._needsConnect = false
    this.remoteAddress = ip

    this._driver.connect(String(port), ip)
  }

  _write(data: any, enc: any, cb?: any) {
    if (this._destroyed) {
      return
    }

    if (typeof enc === 'function') {
      return this._write(data, null, enc)
    }

    if (!this._connected || !this._driver.write(data.buffer)) {
      this._callback = cb
      this._writing = new Array(1)
      this._writing[0] = data
      return
    }

    cb(null)
  }
}

class UTP extends EventEmitter {
  private _driver: any
  private _closing: any
  private _address: any
  private _ticker: any

  constructor(opts?: any) {
    super()

    this._driver = NitroUtp.createDriver()
    this._closing = false
    this._address = null
    this._ticker = null

    const self = this

    this._driver.onMessage = () => {}
    this._driver.onSend = () => {}
    this._driver.onConnection = (port, address, connectionDriver) => {
      const conn = new Connection(this, port, address, connectionDriver)
      self.emit('connection', conn)
    }
    this._driver.onClose = () => {}
  }

  bind(port?: any, ip?: any, onlistening?: any) {
    if (typeof port === 'function') {
      return this.bind(0, null, port)
    }
    if (typeof ip === 'function') {
      return this.bind(port, null, ip)
    }
    if (!port) {
      port = 0
    }
    if (!ip) {
      ip = '0.0.0.0'
    }

    if (this._closing) {
      return
    }

    if (this._address) {
      this.emit('error', new Error('Socket already bound'))
      return
    }

    if (onlistening) {
      this.once('listening', onlistening)
    }

    this._address = ip

    this._driver.bind(String(port), ip)

    // do a tick and start ticker
    this._tick()
    this._startTicker()

    this.emit('listening', this)
  }

  firewall(yes) {
    this._driver.setAcceptConnections(yes ? false : true)
  }

  listen(port, ip, onlistening) {
    if (!this._address) {
      this.bind(port, ip, onlistening)
    }
    this.firewall(false)
  }

  connect(port, ip) {
    this.bind()
    const conn = new Connection(this, port, ip, null)
    conn._connect(port, ip || '127.0.0.1')
    return conn
  }

  destroy() {
    // stop the ticker
    if (this._ticker) {
      clearInterval(this._ticker)
      this._ticker = null
    }
  }

  _tick() {
    this._driver.tick()
  }

  _startTicker() {
    if (this._ticker) {
      clearInterval(this._ticker)
    }
    this._ticker = setInterval(() => {
      this._tick()
    }, 500)
  }
}

export function connect(port, host, opts) {
  const utp = new UTP(opts)
  return utp.connect(port, host)
}

export function createServer(opts: any, onconnection?: any) {
  if (typeof opts === 'function') {
    return createServer(null, opts)
  }
  const server = new UTP(opts)
  if (onconnection) {
    server.on('connection', onconnection)
  }
  return server
}

export default {
  connect,
  createServer,
}

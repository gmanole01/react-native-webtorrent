/**
 * Sample React Native App
 * https://github.com/facebook/react-native
 *
 * @format
 */

import { NewAppScreen } from '@react-native/new-app-screen';
import { StatusBar, StyleSheet, useColorScheme, View } from 'react-native';
import {
  SafeAreaProvider,
  useSafeAreaInsets,
} from 'react-native-safe-area-context';
import { Buffer } from 'buffer';
import WebTorrent from '@rnwebtorrent/webtorrent';

import utp from '@rnwebtorrent/utp';
import { useEffect } from 'react';
import testTorrent from './torrent';

function humanFileSize(bytes, si=false, dp=1) {
  const thresh = si ? 1000 : 1024;

  if (Math.abs(bytes) < thresh) {
    return bytes + ' B';
  }

  const units = si 
    ? ['kB', 'MB', 'GB', 'TB', 'PB', 'EB', 'ZB', 'YB'] 
    : ['KiB', 'MiB', 'GiB', 'TiB', 'PiB', 'EiB', 'ZiB', 'YiB'];
  let u = -1;
  const r = 10**dp;

  do {
    bytes /= thresh;
    ++u;
  } while (Math.round(Math.abs(bytes) * r) / r >= thresh && u < units.length - 1);


  return bytes.toFixed(dp) + ' ' + units[u];
}

function hat(bits: any, base?: any) {
  if (!base) base = 16;
    if (bits === undefined) bits = 128;
    if (bits <= 0) return '0';
    
    var digits = Math.log(Math.pow(2, bits)) / Math.log(base);
    for (var i = 2; digits === Infinity; i *= 2) {
        digits = Math.log(Math.pow(2, bits / i)) / Math.log(base) * i;
    }
    
    var rem = digits - Math.floor(digits);
    
    var res = '';
    
    for (var i = 0; i < Math.floor(digits); i++) {
        var x = Math.floor(Math.random() * base).toString(base);
        res = x + res;
    }
    
    if (rem) {
        var b = Math.pow(base, rem);
        var x = Math.floor(Math.random() * b).toString(base);
        res = x + res;
    }
    
    var parsed = parseInt(res, base);
    if (parsed !== Infinity && parsed >= Math.pow(2, bits)) {
        return hat(bits, base)
    }
    else return res;
}

let _run = false;
function run() {
  if (_run) {
    return;
  }
  _run = true;

  // const server = utp.createServer(function (socket) {
  //   console.log('conn came');

  //   socket.on('data', d => {
  //     console.log(`got data from client: ${d.toString('utf8')}`);

  //     console.log('server is writing');
  //     socket.write(Buffer.from('hey too', 'utf8'));
  //   });
  // });

  // server.listen(10000, '0.0.0.0', () => {
  //   console.log('Server is listening...');
    
  //   const client = utp.connect(10000, '127.0.0.1');

  //   client.on('connect', () => {
  //     console.log('connected');

  //     client.on('data', d => {
  //       console.log(`got data from server: ${d.toString('utf8')}`);
  //     });

  //     client.write(Buffer.from('hey', 'utf8'));
  //   });
  // });

  setTimeout(() => {
    const inst = new WebTorrent({
      dht: false,
      utp: false,
      peerId: Buffer.from(`-UT355W-${hat(48)}`, 'utf8')
    });
    console.log(inst);

    const torrent = inst.add(testTorrent, {
      path: 'test'
    });

    setInterval(() => {
      console.log(torrent.progress, humanFileSize(torrent.downloadSpeed));
    }, 2000);

    console.log(torrent);
  }, 5_000);
}

function App() {
  useEffect(() => {
    run();
  }, []);

  const isDarkMode = useColorScheme() === 'dark';

  return (
    <SafeAreaProvider>
      <StatusBar barStyle={isDarkMode ? 'light-content' : 'dark-content'} />
      <AppContent />
    </SafeAreaProvider>
  );
}

function AppContent() {
  const safeAreaInsets = useSafeAreaInsets();

  return (
    <View style={styles.container}>
      <NewAppScreen
        templateFileName="App.tsx"
        safeAreaInsets={safeAreaInsets}
      />
    </View>
  );
}

const styles = StyleSheet.create({
  container: {
    flex: 1,
  },
});

export default App;

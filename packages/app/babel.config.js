const path = require('path');

module.exports = api => {
  api.cache(false);
  return {
    presets: ['module:@react-native/babel-preset'],
    plugins: [
      "@babel/plugin-transform-export-namespace-from",
      [
        'module-resolver',
        {
          extensions: ['.js', '.ts', '.json', '.jsx', '.tsx'],
          alias: {
            "@rnwebtorrent/utp": path.join(__dirname, '../react-native-nitro-utp/src/index'),
            "@rnwebtorrent/webtorrent": path.join(__dirname, '../webtorrent/index'),
            "path": path.join(__dirname, '../path/index'),
            "node:path": path.join(__dirname, '../path/index'),
            "stream": "streamx",
            "node:stream": "streamx",
            "crypto": path.join(__dirname, '../crypto/index'),
            "node:crypto": path.join(__dirname, '../crypto/index'),
            "node:buffer": "buffer",
            "url": path.join(__dirname, '../url/index'),
            "node:url": path.join(__dirname, '../url/index'),
            "webrtc-polyfill": path.join(__dirname, '../webrtc-polyfill/index'),
            "fs": path.join(__dirname, '../fs/index'),
            "zlib": path.join(__dirname, '../zlib/index'),
            "os": path.join(__dirname, '../os/index'),
            "uint8-util": path.join(__dirname, '../uint8-util/index'),
            "parse-torrent": path.join(__dirname, '../parse-torrent/index'),
            "debug": path.join(__dirname, '../debug/index'),
            'querystring': path.join(__dirname, '../querystring/index'),

            // use the browser version
            "create-hash": path.join(__dirname, './node_modules/create-hash/browser'),

            "dns": "react-native-nitro-dns",
            "net": "react-native-nitro-net",
            "dgram": "react-native-nitro-dgram",
          },
        },
      ],
    ],
  };
};
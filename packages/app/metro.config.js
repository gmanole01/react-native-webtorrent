const { getDefaultConfig, mergeConfig } = require('@react-native/metro-config');
const path = require('path');

/**
 * Metro configuration
 * https://reactnative.dev/docs/metro
 *
 * @type {import('@react-native/metro-config').MetroConfig}
 */
const config = {
    watchFolders: [
        path.resolve(__dirname, '../react-native-nitro-utp'),
        path.resolve(__dirname, '../webtorrent'),
        path.resolve(__dirname, '../path'),
        path.resolve(__dirname, '../crypto'),
        path.resolve(__dirname, '../url'),
        path.resolve(__dirname, '../webrtc-polyfill'),
        path.resolve(__dirname, '../fs'),
        path.resolve(__dirname, '../zlib'),
        path.resolve(__dirname, '../os'),
        path.resolve(__dirname, '../uint8-util'),
        path.resolve(__dirname, '../parse-torrent'),
        path.resolve(__dirname, '../debug'),
        path.resolve(__dirname, '../querystring')
    ],
    resolver: {
        nodeModulesPaths: [
            path.join(__dirname, 'node_modules'),
            path.join(__dirname, '../react-native-nitro-utp/node_modules'),
            path.join(__dirname, '../webtorrent/node_modules')
        ]
    }
};

module.exports = mergeConfig(getDefaultConfig(__dirname), config);

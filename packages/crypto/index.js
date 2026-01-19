import _createHash from 'create-hash';

const globalCrypto = global.crypto;

function randomBytes(size, cb) {
    if (cb) {
        console.log('randomBytes called with callback!!!');
    }

    console.log('randomBytes called');

    const bytes = new Uint8Array(size);
    globalCrypto.getRandomValues(bytes);
    return bytes;
}

function createHash(algo, opts) {
    const h = _createHash(algo, opts);
    console.log('createHash called');
    console.log(h);
    return h;
}

const exports = module.exports;

exports.default = {
    randomBytes,
};
exports.randomBytes = randomBytes;
exports.createHash = createHash;

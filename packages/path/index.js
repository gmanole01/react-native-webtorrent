
function dirname() {
    throw new Error('not implemented yet');
}

const CHAR_DOT = 46;            // char = .
const CHAR_FORWARD_SLASH = 47;  // char = /
const CHAR_BACKWARD_SLASH = 92; // char = \

function isPathSeparator(code) {
  return code === CHAR_FORWARD_SLASH || code === CHAR_BACKWARD_SLASH;
}

function isPosixPathSeparator(code) {
    return code === CHAR_FORWARD_SLASH;
}

function normalizeString(path, allowAboveRoot, separator, isPathSeparator) {
  let res = '';
  let lastSegmentLength = 0;
  let lastSlash = -1;
  let dots = 0;
  let code = 0;
  for (let i = 0; i <= path.length; ++i) {
    if (i < path.length)
      code = String.prototype.charCodeAt.call(path, i);
    else if (isPathSeparator(code))
      break;
    else
      code = CHAR_FORWARD_SLASH;

    if (isPathSeparator(code)) {
      if (lastSlash === i - 1 || dots === 1) {
        // NOOP
      } else if (dots === 2) {
        if (res.length < 2 || lastSegmentLength !== 2 ||
            String.prototype.charCodeAt.call(res, res.length - 1) !== CHAR_DOT ||
            String.prototype.charCodeAt.call(res, res.length - 2) !== CHAR_DOT) {
          if (res.length > 2) {
            const lastSlashIndex = res.length - lastSegmentLength - 1;
            if (lastSlashIndex === -1) {
              res = '';
              lastSegmentLength = 0;
            } else {
              res = String.prototype.slice.call(res, 0, lastSlashIndex);
              lastSegmentLength =
                res.length - 1 - String.prototype.lastIndexOf.call(res, separator);
            }
            lastSlash = i;
            dots = 0;
            continue;
          } else if (res.length !== 0) {
            res = '';
            lastSegmentLength = 0;
            lastSlash = i;
            dots = 0;
            continue;
          }
        }
        if (allowAboveRoot) {
          res += res.length > 0 ? `${separator}..` : '..';
          lastSegmentLength = 2;
        }
      } else {
        if (res.length > 0)
          res += `${separator}${String.prototype.slice.call(path, lastSlash + 1, i)}`;
        else
          res = String.prototype.slice.call(path, lastSlash + 1, i);
        lastSegmentLength = i - lastSlash - 1;
      }
      lastSlash = i;
      dots = 0;
    } else if (code === CHAR_DOT && dots !== -1) {
      ++dots;
    } else {
      dots = -1;
    }
  }
  return res;
}

function normalize(path) {
    // validateString(path, 'path');

    if (path.length === 0)
      return '.';

    const isAbsolute =
      String.prototype.charCodeAt.call(path, 0) === CHAR_FORWARD_SLASH;
    const trailingSeparator =
      String.prototype.charCodeAt.call(path, path.length - 1) === CHAR_FORWARD_SLASH;

    // Normalize the path
    path = normalizeString(path, !isAbsolute, '/', isPosixPathSeparator);

    if (path.length === 0) {
      if (isAbsolute)
        return '/';
      return trailingSeparator ? './' : '.';
    }
    if (trailingSeparator)
      path += '/';

    return isAbsolute ? `/${path}` : path;
}

function join(...args) {
    if (args.length === 0)
      return '.';

    const path = [];
    for (let i = 0; i < args.length; ++i) {
      const arg = args[i];
      // validateString(arg, 'path');
      if (arg.length > 0) {
        path.push(arg);
      }
    }

    if (path.length === 0)
      return '.';

    return normalize(Array.prototype.join.call(path, '/'));
}

const sep = '/';

const exports = module.exports;

exports.default = {
    dirname,
    join,
    sep
};

exports.sep = sep;
exports.join = join;
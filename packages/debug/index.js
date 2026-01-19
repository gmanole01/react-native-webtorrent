
function debug(name) {
    console.log('debug called', arguments);

    return (...args) => {
        // return;
        console.log(name, ...args);
    };
}

module.exports = debug;

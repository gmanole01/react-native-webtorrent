#include <sys/socket.h>
#include <netdb.h>

#include "HybridNitroUtpConnectionDriver.hpp"
#include "log.h"
#include "utp.h"

namespace margelo::nitro::nitroutp {

void HybridNitroUtpConnectionDriver::connect(const std::string& port, const std::string& address) {
    LOGI("connect called");

    struct addrinfo hints, *res;
	int error;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */
    hints.ai_socktype = SOCK_DGRAM; /* Datagram socket */
    hints.ai_flags = AI_PASSIVE;    /* For wildcard IP address */
    hints.ai_protocol = 0;          /* Any protocol */
    hints.ai_canonname = NULL;
    hints.ai_addr = NULL;
    hints.ai_next = NULL;

    if ((error = getaddrinfo(address.c_str(), port.c_str(), &hints, &res))) {
        LOGI("Could not get address info");
        return;
    }

    std::shared_ptr<HybridNitroUtpDriver> driver = std::static_pointer_cast<HybridNitroUtpDriver>(_driver);

    _socket = utp_create_socket(driver->_utp);

    utp_set_userdata(_socket, this);

    int ret = utp_connect(_socket, res->ai_addr, res->ai_addrlen);

    if (ret < 0) {
        // not connected
        // @TODO: maybe emit on error
        LOGI("CONNECT ERROR FROM utp_connect");
    }
    
    freeaddrinfo(res);

    LOGI("connect done");
}

void HybridNitroUtpConnectionDriver::write(const std::shared_ptr<ArrayBuffer>& data) {
    LOGI("write(): called");

    int ret = utp_write(_socket, data->data(), data->size());

    LOGI("write done");
}

// Events

std::function<void(const std::shared_ptr<ArrayBuffer>& /* data */)> HybridNitroUtpConnectionDriver::getOnRead() {
    return _onRead;
}
void HybridNitroUtpConnectionDriver::setOnRead(const std::function<void(const std::shared_ptr<ArrayBuffer>& /* data */)>& onRead) {
    _onRead = onRead;
}

std::function<void()> HybridNitroUtpConnectionDriver::getOnDrain() {
    return _onDrain;
}
void HybridNitroUtpConnectionDriver::setOnDrain(const std::function<void()>& onDrain) {
    _onDrain = onDrain;
}

std::function<void()> HybridNitroUtpConnectionDriver::getOnEnd() {
    return _onEnd;
}
void HybridNitroUtpConnectionDriver::setOnEnd(const std::function<void()>& onEnd) {
    _onEnd = onEnd;
}

std::function<void()> HybridNitroUtpConnectionDriver::getOnError() {
    return _onError;
}
void HybridNitroUtpConnectionDriver::setOnError(const std::function<void()>& onError) {
    _onError = onError;
}

std::function<void()> HybridNitroUtpConnectionDriver::getOnClose() {
    return _onClose;
}
void HybridNitroUtpConnectionDriver::setOnClose(const std::function<void()>& onClose) {
    _onClose = onClose;
}

std::function<void()> HybridNitroUtpConnectionDriver::getOnConnect() {
    return _onConnect;
}
void HybridNitroUtpConnectionDriver::setOnConnect(const std::function<void()>& onConnect) {
    _onConnect = onConnect;
}

} // namespace margelo::nitro::nitroutp

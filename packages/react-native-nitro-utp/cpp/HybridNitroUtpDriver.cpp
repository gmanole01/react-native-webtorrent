#include <sys/socket.h>
#include <functional>
#include <map>
#include <mutex>
#include <pthread.h>
#include <thread>
#include <chrono>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <netdb.h>
#include <string.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <poll.h>
#include <netdb.h>
#include <stdio.h>

#include "HybridNitroUtpDriver.hpp"
#include "HybridNitroUtpConnectionDriver.hpp"
#include "log.h"
#include "utp.h"

namespace margelo::nitro::nitroutp {

uint64 callback_on_read(utp_callback_arguments *a) {
    HybridNitroUtpConnectionDriver* self = (HybridNitroUtpConnectionDriver*) utp_get_userdata(a->socket);

    auto arrayBuffer = ArrayBuffer::copy(a->buf, a->len);

    if (self->_onRead) {
        self->_onRead(arrayBuffer);
    } else {
        LOGI("No onRead");
    }

	return 0;
}

uint64 callback_on_firewall(utp_callback_arguments *a)
{
    HybridNitroUtpDriver* self = (HybridNitroUtpDriver*) utp_context_get_userdata(a->context);
    if (self->_acceptConnections) {
        LOGI("Connection accepted");
        return 0;
    }
    LOGI("Connection rejected");
    return 1;
}

int ipv4_to_string(const struct sockaddr_in* src, char* ip) {
    if (!inet_ntop(AF_INET, &(src->sin_addr), ip, INET_ADDRSTRLEN)) {
        return 0;
    }
    return -1;
}

inline static void
utp_rn_parse_address (struct sockaddr *name, char *ip, int *port) {
  struct sockaddr_in *name_in = (struct sockaddr_in *) name;
  *port = ntohs(name_in->sin_port);
  ipv4_to_string(name_in, ip);
}

uint64 callback_on_accept(utp_callback_arguments *a)
{
    LOGI("Connection came");

    HybridNitroUtpDriver* driver = (HybridNitroUtpDriver*) utp_context_get_userdata(a->context);
    utp_socket* socket = a->socket;

    struct sockaddr addr;
    socklen_t addr_len = sizeof(addr);
    utp_getpeername(a->socket, &addr, &addr_len);

    int port;
    char ip[INET_ADDRSTRLEN];
    utp_rn_parse_address(&addr, ip, &port);

    // create the connection driver
    std::shared_ptr<HybridNitroUtpConnectionDriver> connDriver = std::make_shared<HybridNitroUtpConnectionDriver>(std::shared_ptr<HybridNitroUtpDriver>(driver));
    // assign the socket received from libutp
    connDriver->_socket = socket;

    HybridNitroUtpConnectionDriver* connDriverPtr = connDriver.get();

    utp_set_userdata(a->socket, connDriverPtr);

    std::string ipStr(ip, strlen(ip));

    // emit the js event
    driver->_onConnection(static_cast<double>(port), ipStr, connDriver);

	return 0;
}

uint64 callback_on_error(utp_callback_arguments *a)
{
    HybridNitroUtpConnectionDriver* self = (HybridNitroUtpConnectionDriver*) utp_get_userdata(a->socket);

    int error = a->error_code;

    LOGI("UTP error: %d\n", error);

    if (self->_onError) {
        self->_onError();
    }

	return 0;
}

uint64 callback_on_state_change(utp_callback_arguments *a) {
    HybridNitroUtpConnectionDriver* connDriver = (HybridNitroUtpConnectionDriver*) utp_get_userdata(a->socket);

	switch (a->state) {
		case UTP_STATE_CONNECT:
		case UTP_STATE_WRITABLE:
            LOGI("Will call onConnect");
            if (connDriver->_onConnect) {
                connDriver->_onConnect();
            } else {
                LOGI("No onConnect set");
            }
			break;

		case UTP_STATE_EOF:
			// debug("Received EOF from socket\n");
			// utp_eof_flag = 1;
			// if (utp_shutdown_flag) {
			// 	utp_close(a->socket);
			// }
            LOGI("EOF");
			break;

		case UTP_STATE_DESTROYING:
			// debug("UTP socket is being destroyed; exiting\n");

            // @TODO: call event

            LOGI("Destroying");

			// s = NULL;
			// quit_flag = 1;
			break;
	}

	return 0;
}

uint64 callback_sendto(utp_callback_arguments *a)
{
    LOGI("wants to send");
    HybridNitroUtpDriver* self = (HybridNitroUtpDriver*) utp_context_get_userdata(a->context);
    sendto(self->_fd, a->buf, a->len, 0, a->address, a->address_len);
	return 0;
}

HybridNitroUtpDriver::HybridNitroUtpDriver() : HybridObject(TAG), HybridNitroUtpDriverSpec() {
    // this is init
    struct addrinfo hints, *res;
	struct sockaddr_in sin, *sinp;
	int error;

    // create and return handler
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        LOGI("Could not create socket");
        return;
    }

    _fd = sock;

    // socket created, initialize utp
    _utp = utp_init(2);

    utp_context_set_userdata(_utp, this);

    // @TODO: maybe implement this later
    // utp_set_callback(utp, UTP_LOG,              &callback_log);
	utp_set_callback(_utp, UTP_SENDTO,           &callback_sendto);
	utp_set_callback(_utp, UTP_ON_ERROR,         &callback_on_error);
	utp_set_callback(_utp, UTP_ON_STATE_CHANGE,  &callback_on_state_change);
	utp_set_callback(_utp, UTP_ON_READ,          &callback_on_read);
	utp_set_callback(_utp, UTP_ON_FIREWALL,      &callback_on_firewall);
	utp_set_callback(_utp, UTP_ON_ACCEPT,        &callback_on_accept);

    LOGI("done");
}

void HybridNitroUtpDriver::bind(const std::string& port, const std::string& address) {
    if (_fd < 0) {
        return;
    }

    struct addrinfo hints, *res;
	int error;

    memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_DGRAM;
	hints.ai_protocol = IPPROTO_UDP;

    if ((error = getaddrinfo(address.c_str(), port.c_str(), &hints, &res))) {
        LOGI("Could not get address info");
        freeaddrinfo(res);
        return;
    }

    bool bound = true;

	if (::bind(_fd, res->ai_addr, res->ai_addrlen) != 0) {
        bound = false;
    }

    freeaddrinfo(res);

    _bound = bound;

    if (bound) {
        LOGI("Bound!");
    } else {
        LOGI("NOT BOUND!");
    }
}

void HybridNitroUtpDriver::tick() {
    if (_fd < 0 || _utp == nullptr || !_bound) {
        return;
    }

    struct pollfd pfds[1];

    pfds[0].fd = _fd;
    pfds[0].events = POLLIN;

    unsigned char socket_data[65536];
	struct sockaddr_in src_addr;
	socklen_t addrlen = sizeof(src_addr);
	ssize_t len; 

    // we can tick
    int pr = poll(pfds, 1, 0);
    if (pr < 0) {
        LOGI("poll error");
    } else if (pr == 0) {
        // poll timeout
        // LOGI("poll timeout");
    } else {
        if ((pfds[0].revents & POLLIN) == POLLIN) {
            while (1) {
				len = recvfrom(_fd, socket_data, sizeof(socket_data), MSG_DONTWAIT, (struct sockaddr *)&src_addr, &addrlen);
				if (len < 0) {
					if (errno == EAGAIN || errno == EWOULDBLOCK) {
                        // LOGI("Maybe no data to read?");
						utp_issue_deferred_acks(_utp);
						break;
					} else {
                        // error while reading
                        LOGI("error reading");
                    }
				}

				LOGI("Received %zd byte UDP packet from %s:%d\n", len, inet_ntoa(src_addr.sin_addr), ntohs(src_addr.sin_port));

				if (! utp_process_udp(_utp, socket_data, len, (struct sockaddr *)&src_addr, addrlen)) {
                    LOGI("Packet not processed by UTP");
                }
			}
        }
    }

    // @TODO: here we need to call on_message from the recv

    utp_issue_deferred_acks(_utp);
    utp_check_timeouts(_utp);
}

void HybridNitroUtpDriver::setAcceptConnections(bool a) {
    if (a) {
        _acceptConnections = 1;
    } else {
        _acceptConnections = 0;
    }
}

std::function<void()> HybridNitroUtpDriver::getOnMessage() {
    return _onMessage;
}
void HybridNitroUtpDriver::setOnMessage(const std::function<void()>& onMessage) {
    _onMessage = onMessage;
}

std::function<void()> HybridNitroUtpDriver::getOnSend() {
    return _onSend;
}
void HybridNitroUtpDriver::setOnSend(const std::function<void()>& onSend) {
    _onSend = onSend;
}

std::function<void(double /* port */, const std::string& /* address */, const std::shared_ptr<HybridNitroUtpConnectionDriverSpec>& /* conn */)> HybridNitroUtpDriver::getOnConnection() {
    return _onConnection;
}
void HybridNitroUtpDriver::setOnConnection(
    const std::function<void(double /* port */,
    const std::string& /* address */,
    const std::shared_ptr<HybridNitroUtpConnectionDriverSpec>& /* conn */)>& onConnection
) {
    _onConnection = onConnection;
}

std::function<void()> HybridNitroUtpDriver::getOnClose() {
    return _onClose;
}
void HybridNitroUtpDriver::setOnClose(const std::function<void()>& onClose) {
    _onClose = onClose;
}

} // namespace margelo::nitro::nitroutp

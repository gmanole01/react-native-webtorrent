#pragma once
#include <vector>
#include "HybridNitroUtpDriverSpec.hpp"
#include "utp.h"

namespace margelo::nitro::nitroutp {
class HybridNitroUtpDriver : public HybridNitroUtpDriverSpec {
    public:
        HybridNitroUtpDriver();

        // Methods
        void bind(const std::string& port, const std::string& address);
        void tick();
        void setAcceptConnections(bool a);
       
        // Properties
        std::function<void()> getOnMessage();
        void setOnMessage(const std::function<void()>& onMessage);
        std::function<void()> getOnSend();
        void setOnSend(const std::function<void()>& onSend);
        std::function<void(double /* port */, const std::string& /* address */, const std::shared_ptr<HybridNitroUtpConnectionDriverSpec>& /* conn */)> getOnConnection();
        void setOnConnection(const std::function<void(double /* port */, const std::string& /* address */, const std::shared_ptr<HybridNitroUtpConnectionDriverSpec>& /* conn */)>& onConnection);
        std::function<void()> getOnClose();
        void setOnClose(const std::function<void()>& onClose);

        int _fd;
        utp_context* _utp = nullptr;
        bool _bound = false;
        int _acceptConnections = 0;

        // events
        std::function<void()> _onMessage;
        std::function<void()> _onSend;
        std::function<void(double /* port */, const std::string& /* address */, const std::shared_ptr<HybridNitroUtpConnectionDriverSpec>& /* conn */)> _onConnection;
        std::function<void()> _onClose;
    };
} // namespace margelo::nitro::nitroutp

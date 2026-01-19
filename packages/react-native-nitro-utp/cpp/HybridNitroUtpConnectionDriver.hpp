#pragma once
#include <vector>
#include "HybridNitroUtpConnectionDriverSpec.hpp"
#include "HybridNitroUtpDriver.hpp"
#include "utp.h"

namespace margelo::nitro::nitroutp {
class HybridNitroUtpConnectionDriver : public HybridNitroUtpConnectionDriverSpec {
    public:
        HybridNitroUtpConnectionDriver() : HybridObject(TAG), HybridNitroUtpConnectionDriverSpec() {}

        HybridNitroUtpConnectionDriver(std::shared_ptr<HybridNitroUtpDriverSpec> driver) : HybridObject(TAG), HybridNitroUtpConnectionDriverSpec(), _driver(driver) {}

        // Methods
        void connect(const std::string& port, const std::string& address);
        void write(const std::shared_ptr<ArrayBuffer>& data);

        // Properties
        std::function<void(const std::shared_ptr<ArrayBuffer>& /* data */)> getOnRead();
        void setOnRead(const std::function<void(const std::shared_ptr<ArrayBuffer>& /* data */)>& onRead);
        std::function<void()> getOnDrain();
        void setOnDrain(const std::function<void()>& onDrain);
        std::function<void()> getOnEnd();
        void setOnEnd(const std::function<void()>& onEnd);
        std::function<void()> getOnError();
        void setOnError(const std::function<void()>& onError);
        std::function<void()> getOnClose();
        void setOnClose(const std::function<void()>& onClose);
        std::function<void()> getOnConnect();
        void setOnConnect(const std::function<void()>& onConnect);

        std::shared_ptr<HybridNitroUtpDriverSpec> _driver;
        utp_socket* _socket;

        // events
        std::function<void(const std::shared_ptr<ArrayBuffer>& /* data */)> _onRead;
        std::function<void()> _onDrain;
        std::function<void()> _onEnd;
        std::function<void()> _onError;
        std::function<void()> _onClose;
        std::function<void()> _onConnect;
    };
} // namespace margelo::nitro::nitroutp

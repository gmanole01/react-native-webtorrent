#include "HybridNitroUtp.hpp"
#include "HybridNitroUtpDriver.hpp"
#include "HybridNitroUtpConnectionDriver.hpp"

namespace margelo::nitro::nitroutp {

std::shared_ptr<HybridNitroUtpDriverSpec> HybridNitroUtp::createDriver() {
    return std::make_shared<HybridNitroUtpDriver>();
}
std::shared_ptr<HybridNitroUtpConnectionDriverSpec> HybridNitroUtp::createConnectionDriver(const std::shared_ptr<HybridNitroUtpDriverSpec>& driver) {
    return std::make_shared<HybridNitroUtpConnectionDriver>(driver);
}

} // namespace margelo::nitro::nitroutp

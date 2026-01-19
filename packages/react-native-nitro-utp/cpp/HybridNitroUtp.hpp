#pragma once
#include <vector>
#include "HybridNitroUtpSpec.hpp"

#include "HybridNitroUtpDriver.hpp"
#include "HybridNitroUtpConnectionDriver.hpp"

namespace margelo::nitro::nitroutp {
class HybridNitroUtp : public HybridNitroUtpSpec {
    public:
        HybridNitroUtp() : HybridObject(TAG), HybridNitroUtpSpec() {}
       
        std::shared_ptr<HybridNitroUtpDriverSpec> createDriver();
        std::shared_ptr<HybridNitroUtpConnectionDriverSpec> createConnectionDriver(const std::shared_ptr<HybridNitroUtpDriverSpec>& driver);
    };
} // namespace margelo::nitro::nitroutp

#pragma once
#include <quantum/server/reqres/rest_https_server.hpp>

namespace quantum::server {
    class ServerFactory {
    public:
        static std::unique_ptr<Server> create(const std::shared_ptr<Config>& config) {
            const auto type = config->get<std::string>("serverType", "GENERIC");
            if (type == "REST_HTTPS") {
                return std::make_unique<reqres::RestHttpsServer>(config);
            }
            throw std::runtime_error("Unknown server type: " + type);
        }
    };
}
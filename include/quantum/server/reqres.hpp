#pragma once
#include <quantum/server/server.hpp>

namespace quantum::server {
    class RequestResponseServer : public Server {
    public:
        using Server::Server; // Inherit RAII constructor
        bool authorize(const std::string& credentials, const std::string& resource) override = 0;
    };
}
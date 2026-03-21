#pragma once
#include <Poco/Net/HTTPRequestHandlerFactory.h>
#include <Poco/Net/HTTPServerRequest.h>
#include <quantum/config.hpp>
#include <memory>

namespace quantum::server::reqres {

    class RestHttpsServer;

    class HandlerFactory : public Poco::Net::HTTPRequestHandlerFactory {
    public:
        explicit HandlerFactory(std::shared_ptr<Config> config, RestHttpsServer* server)
            : m_config(std::move(config)), m_server(server) {}

        ~HandlerFactory() override = default;

        Poco::Net::HTTPRequestHandler* createRequestHandler(const Poco::Net::HTTPServerRequest& request) override {
            return createHandler(request.getURI(), request);
        }

    protected:
        virtual Poco::Net::HTTPRequestHandler* createHandler(
            const std::string& uri,
            const Poco::Net::HTTPServerRequest& request) = 0;

        std::shared_ptr<Config> m_config;
        RestHttpsServer* m_server;
    };
}
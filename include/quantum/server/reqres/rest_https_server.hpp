#pragma once
#include <quantum/server/reqres.hpp>
#include <quantum/security/password_verifier.hpp>
#include <quantum/server/reqres/handler_factory.hpp>
#include <Poco/Net/HTTPServer.h>

namespace quantum::server::reqres {
    class DefaultHandlerFactory : public HandlerFactory {
    public:
        using HandlerFactory::HandlerFactory;
    protected:
        Poco::Net::HTTPRequestHandler* createHandler(
            const std::string& uri,
            const Poco::Net::HTTPServerRequest& request) override {
            return nullptr;
        }
    };

    class RestHttpsServer : public RequestResponseServer {
    public:
        using RequestResponseServer::RequestResponseServer;
        bool setup() override;
        bool setup(const Poco::SharedPtr<HandlerFactory>& pFactory);
        void start() override;
        void stop() override;
        void applyConfiguration(const Config& config) override;
        bool authorize(const std::string& username, const std::string& password) override;

    private:
        Poco::SharedPtr<HandlerFactory> m_pFactory;
        std::string m_host;
        int m_port;
        bool m_authEnabled;
        std::unique_ptr<Poco::Net::HTTPServer> m_pServer;
    };
}
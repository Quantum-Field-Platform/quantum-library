#pragma once
#include <memory>
#include <string>
#include <atomic>
#include <quantum/config.hpp>
#include <quantum/logger.hpp>
#include <quantum/server/status.hpp>

namespace quantum::server
{
    class Server
    {
    public:
        explicit Server(std::shared_ptr<Config> config);
        virtual ~Server();
        virtual bool setup() = 0;
        virtual void start() = 0;
        virtual void stop() = 0;
        virtual bool authorize(const std::string& identityToken, const std::string& resource) = 0;
        [[nodiscard]] virtual ServerStatus healthCheck() const;

    protected:
        virtual void applyConfiguration(const Config& config) = 0;
        Logger& log() { return m_logger; }
        std::string m_serverName;
        std::shared_ptr<Config> m_config;
        std::atomic<ServerStatus::Status> m_status;
        std::atomic<bool> m_isRunning;
        size_t m_configCallbackId{0};

    private:
        Logger m_logger;
    };
}
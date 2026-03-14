#pragma once
#include <memory>
#include <string>
#include <atomic>
#include <quantum/config.hpp>
#include <quantum/logger.hpp>
#include <quantum/server/status.hpp>
#include <quantum/constants.hpp>

namespace quantum::server
{
    class Server
    {
    public:
        explicit Server(std::shared_ptr<Config> config)
            : m_config(std::move(config)),
              m_status(ServerStatus::Status::Created), // Explicit initial state
              m_isRunning(false)
        {
            // Initial bootstrap of the server identity
            m_serverName = m_config->get<std::string>(SERVER_NAME_URL, SERVER_NAME_DEFAULT);
            if (m_serverName.empty()) m_serverName = SERVER_NAME_DEFAULT;
            // Initialize the logger for the first time
            m_logger.configure(*m_config);
            m_logger.info("Server '" + m_serverName + "' base initialized. Logger is ready.");
            // Register the reactive configuration callback
            m_config->onChange([this](const Config& newConfig) {
                m_logger.info("Configuration change detected. Re-applying...");
                m_logger.configure(newConfig);
                this->applyConfiguration(newConfig);
            });
        }

        virtual ~Server() = default;

        // Life-cycle methods to be implemented by children
        virtual bool setup() = 0;
        virtual void start() = 0;
        virtual void stop() = 0;

        // Security and Monitoring
        virtual bool authorize(const std::string& identityToken, const std::string& resource) = 0;

        [[nodiscard]] virtual ServerStatus healthCheck() const {
            return ServerStatus(m_status.load());
        }

    protected:
        virtual void applyConfiguration(const Config& config) = 0;
        // Accessor for the logger (to be used by derived classes)
        Logger& log() { return m_logger; }

        std::string m_serverName;
        std::shared_ptr<Config> m_config;
        std::atomic<ServerStatus::Status> m_status; // Storing the enum directly for atomicity
        std::atomic<bool> m_isRunning;

    private:
        Logger m_logger;
    };
}
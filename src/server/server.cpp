#include <quantum/server/server.hpp>
#include <quantum/constants.hpp>

quantum::server::Server::Server(std::shared_ptr<Config> config)
            : m_config(std::move(config)),
              m_status(ServerStatus::Status::Created),
              m_isRunning(false) {
    m_serverName = m_config->get<std::string>(SERVER_NAME_URL, SERVER_NAME_DEFAULT);
    if (m_serverName.empty()) m_serverName = SERVER_NAME_DEFAULT;
    m_logger.configure(*m_config);
    m_logger.info("Server '" + m_serverName + "' base initialized. Logger is ready.");
    m_configCallbackId = m_config->onChange([this](const Config& newConfig) {
        if (m_status.load() == ServerStatus::Status::Created)
            return;
        m_logger.info("Configuration change detected. Re-applying...");
        m_logger.configure(newConfig);
        applyConfiguration(newConfig);
    });
}

quantum::server::Server::~Server()
{
    if (m_config) {
        m_config->unsubscribe(m_configCallbackId);
    }
}

quantum::server::ServerStatus quantum::server::Server::healthCheck() const {
    return ServerStatus(m_status.load());
}

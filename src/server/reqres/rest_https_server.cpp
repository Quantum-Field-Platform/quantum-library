#include <quantum/server/reqres/rest_https_server.hpp>
#include <quantum/server/reqres/handler_factory.hpp>
#include <Poco/Net/HTTPServerParams.h>
#include <Poco/Net/ServerSocket.h>

bool quantum::server::reqres::RestHttpsServer::setup() {
    if (m_pFactory.isNull()) {
        log().info("No specific HandlerFactory provided. Using DefaultHandlerFactory.");
        m_pFactory = new DefaultHandlerFactory(m_config, this);
    }
    return setup(m_pFactory);
}

bool quantum::server::reqres::RestHttpsServer::setup(const Poco::SharedPtr<HandlerFactory>& pFactory) {
    m_pFactory = pFactory;
    m_status = ServerStatus::Status::Starting;

    try {
        if (m_pFactory.isNull()) {
            throw std::runtime_error("Handler Factory is null. Cannot initialize server.");
        }

        m_host = m_config->get<std::string>("network/host", "127.0.0.1");
        m_port = m_config->get<int>("network/port", 8080);

        auto params = new Poco::Net::HTTPServerParams();
        params->setKeepAlive(true);
        params->setKeepAliveTimeout(Poco::Timespan(m_config->get<int>("resilience/keepAliveTimeoutS", 60), 0));
        params->setTimeout(Poco::Timespan(0, m_config->get<int>("resilience/requestTimeoutMs", 30000) * 1000));
        params->setMaxThreads(16);

        const Poco::Net::SocketAddress address(m_host, static_cast<Poco::UInt16>(m_port));
        Poco::Net::ServerSocket socket(address);

        m_pServer = std::make_unique<Poco::Net::HTTPServer>(
            m_pFactory,
            socket,
            params
        );

        m_authEnabled = m_config->get<bool>("auth/enabled", false);

        log().info("Engine ready in Proxy Mode on " + m_host + ":" + std::to_string(m_port));
        if (m_authEnabled) log().info("Authentication is ENABLED.");

        m_status = ServerStatus::Status::Running;
        return true;

    } catch (const std::exception& e) {
        log().error("Failed to setup Internal Server: " + std::string(e.what()));
        m_status = ServerStatus::Status::Error;
        return false;
    }
}

void quantum::server::reqres::RestHttpsServer::start() {
    if (m_pServer) {
        m_pServer->start();
        log().info("Engine is now listening for proxy requests...");
    }
}

void quantum::server::reqres::RestHttpsServer::stop() {
    if (m_pServer) {
        m_pServer->stopAll(true);
    }
    m_status = ServerStatus::Status::Stopped;
    log().info("Engine stopped.");
}

void quantum::server::reqres::RestHttpsServer::applyConfiguration(const Config& config) {
    log().info("Hot-reloading configuration...");
    m_authEnabled = config.get<bool>("auth/enabled", m_authEnabled);

    const auto newLogLevel = config.get<std::string>("logger/level", "info");
    log().setLevel(newLogLevel);

    log().info("Engine: configuration updated successfully.");
}

bool quantum::server::reqres::RestHttpsServer::authorize(const std::string& username, const std::string& password) {
    if (!m_authEnabled) return true;
    for (int i = 0; ; ++i) {
        std::string path = "auth/credentials/" + std::to_string(i);
        if (!m_config->exist(path)) {
            path = "auth/credentials[" + std::to_string(i) + "]";
            if (!m_config->exist(path)) break;
        }
        if (auto storedUser = m_config->get<std::string>(path + "/username", ""); storedUser == username) {
            if (const auto storedHash = m_config->get<std::string>(path + "/passwordHash", ""); security::PasswordVerifier::verify(password, storedHash, security::HashAlgorithm::Bcrypt)) {
                log().info("Authenticated: " + username);
                return true;
            }
            log().warn("Wrong password for: " + username);
            return false;
        }
    }
    log().warn("User not found: " + username);
    return false;
}
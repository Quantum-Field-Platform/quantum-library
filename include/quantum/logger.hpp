#pragma once
#include <string>
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <quantum/config.hpp>
#include <quantum/constants.hpp>

namespace quantum
{
    class Logger
    {
    public:
        Logger() = default;

        void configure(const Config& config) {
            try
            {
                // Read from config file using the new template-based get()
                auto serverName = config.get<std::string>(SERVER_NAME_URL, SERVER_NAME_DEFAULT);
                if (serverName.empty()) serverName = SERVER_NAME_DEFAULT;
                const auto level   = config.get<std::string>(LOG_LEVEL_URL, LOG_LEVEL_DEFAULT);
                const auto logDir  = config.get<std::string>(LOG_DIR_URL, LOG_DIR_DEFAULT);
                const auto maxSize = config.get<std::size_t>(LOG_MAX_SIZE_URL, LOG_MAX_SIZE_DEFAULT);
                const int maxFiles = config.get<int>(LOG_MAX_FILES_URL, LOG_MAX_FILES_DEFAULT);

                const std::time_t now = std::time(nullptr);
                const std::tm* localTime = std::localtime(&now);
                char timeBuf[20];
                std::strftime(timeBuf, sizeof(timeBuf), "%Y%m%d_%H%M%S", localTime);
                const std::string datetime(timeBuf);
                const std::string separator = (logDir.empty() || logDir.back() == '/') ? "" : "/";
                std::string logPath = logDir + separator + serverName + "_" + datetime + LOG_EXTENSION;

                auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
                auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(logPath, maxSize, maxFiles);
                // Create multi-sink logger
                m_internalLogger = std::make_shared<spdlog::logger>(
                    serverName,
                    spdlog::sinks_init_list{console_sink, file_sink}
                );
                // Set global default, pattern and flush policy
                spdlog::set_default_logger(m_internalLogger);
                m_internalLogger->set_pattern(LOG_FORMAT);
                // Flush on warn to ensure logs survive unexpected reboots
                m_internalLogger->flush_on(spdlog::level::warn);
                this->setLevel(level);
            } catch (const spdlog::spdlog_ex& ex) {
                std::cerr << "[quantum::Logger] Log initialization failed: " << ex.what() << std::endl;
            }
        }

        void setLevel(const std::string& level) const {
            if (!m_internalLogger) return;
            const auto newLevel = spdlog::level::from_str(level);
            if (newLevel == spdlog::level::info && level != "info") {
                std::cerr << "[quantum::Logger] Warning: Invalid log level '" << level
                          << "'. Defaulting to 'info'." << std::endl;
            }
            m_internalLogger->set_level(newLevel);
        }

        // Thread-safe logging methods
        void info(const std::string& msg)     const { if (m_internalLogger) m_internalLogger->info(msg); }
        void warn(const std::string& msg)     const { if (m_internalLogger) m_internalLogger->warn(msg); }
        void error(const std::string& msg)    const { if (m_internalLogger) m_internalLogger->error(msg); }
        void critical(const std::string& msg) const { if (m_internalLogger) m_internalLogger->critical(msg); }
        void debug(const std::string& msg)    const { if (m_internalLogger) m_internalLogger->debug(msg); }
        void trace(const std::string& msg)    const { if (m_internalLogger) m_internalLogger->trace(msg); }

    private:
        std::shared_ptr<spdlog::logger> m_internalLogger;
    };
}
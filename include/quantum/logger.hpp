#pragma once
#include <string>
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <quantum/config.hpp>

namespace quantum
{
    class Logger
    {
    public:
        Logger() = default;

        void configure(const Config& config);
        void setLevel(const std::string& level) const;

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
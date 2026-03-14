#pragma once
#include <string>

namespace quantum
{
    //logger
    const std::string SERVER_NAME_URL = "serverName";
    const std::string SERVER_NAME_DEFAULT = "QuantumServer";
    const std::string LOG_LEVEL_URL = "logger/level";
    const std::string LOG_LEVEL_DEFAULT = "info";
    const std::string LOG_DIR_URL = "logger/logDir";
    const std::string LOG_DIR_DEFAULT = "./logs/";
    const std::string LOG_MAX_SIZE_URL = "maxSize";
    constexpr int LOG_MAX_SIZE_DEFAULT = 5242880;
    const std::string LOG_MAX_FILES_URL = "logger/maxFiles";
    constexpr int LOG_MAX_FILES_DEFAULT = 3;
    const std::string LOG_FORMAT = "[%Y-%m-%d %H:%M:%S.%e] [%n] [%^%l%$] %v";
    const std::string LOG_EXTENSION = ".log";
}
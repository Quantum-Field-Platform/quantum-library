#pragma once
#include <fstream>
#include <string>
#include <regex>
#include <iostream>
#include <sys/utsname.h>
#include <quantum/version.hpp>

namespace quantum::system {

    struct HostDetails {
        std::string osName;
        std::string osVersion;
        std::string libVersion;
        std::string kernel;
        std::string arch;
        std::string prettyName;
    };

    class SystemInfo {
    public:
        static HostDetails getDetails() {
            HostDetails details;
            utsname buffer;
            if (uname(&buffer) == 0) {
                details.kernel = buffer.release;
                details.arch = buffer.machine;
            }
            if (std::ifstream file("/etc/os-release"); file.is_open()) {
                std::string line;
                while (std::getline(file, line)) {
                    if (line.find("NAME=") == 0 && line.find("PRETTY_NAME") == std::string::npos)
                        details.osName = extractValue(line);
                    else if (line.find("VERSION_ID=") == 0)
                        details.osVersion = extractValue(line);
                    else if (line.find("PRETTY_NAME=") == 0)
                        details.prettyName = extractValue(line);
                }
            }
            details.libVersion = VERSION_STRING;
            return details;
        }

    private:
        static std::string extractValue(const std::string& entry) {
            const size_t start = entry.find('=');
            if (start == std::string::npos) return "";
            std::string value = entry.substr(start + 1);
            value.erase(std::remove(value.begin(), value.end(), '\"'), value.end());
            return value;
        }
    };
}
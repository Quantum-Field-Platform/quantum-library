#pragma once
#include <fstream>
#include <string>
#include <regex>
#include <iostream>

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
        static HostDetails getDetails();

    private:
        static std::string extractValue(const std::string& entry);
    };
}
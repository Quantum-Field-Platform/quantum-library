#pragma once
#include <stdexcept>
#include <string>

namespace quantum::server
{
    struct ServerStatus {
        enum class Status
        {
            Created,    // Server created
            Starting,   // Server in setup phase
            Running,    // Server is active and accept requests
            Stopping,   // Server is doing the graceful shutdown
            Stopped,    // Server is stopped
            Degraded,   // Server is active but with limited resources or partial errors
            Error       // Server is in a critical state
        };
        Status value;
        explicit ServerStatus(const Status s) : value(s) {}
        [[nodiscard]] std::string toString() const {
            switch (value) {
            case Status::Created: return "Created";
            case Status::Starting: return "Starting";
            case Status::Running: return "Running";
            case Status::Stopping: return "Stopping";
            case Status::Stopped: return "Stopped";
            case Status::Degraded: return "Degraded";
            case Status::Error: return "Error";
            default: ;
                throw std::out_of_range("Unknown status");
            }
        }
        bool operator==(const Status s) const { return value == s; }
        bool operator!=(const Status s) const { return value != s; }
    };
}
#pragma once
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
        [[nodiscard]] std::string toString() const;
        bool operator==(const Status s) const { return value == s; }
        bool operator!=(const Status s) const { return value != s; }
    };
}
#include <quantum/server/status.hpp>
#include <stdexcept>

std::string quantum::server::ServerStatus::toString() const {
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
#include <quantum/config.hpp>
#include <sys/inotify.h>
#include <unistd.h>
#include <stdexcept>

namespace quantum {

    Config::Config(const std::string& filePath) : m_filePath(filePath) {
        // Initial file check
        std::ifstream f(m_filePath);
        if (!f.is_open()) {
            throw std::runtime_error("[quantum::Config] Could not open config file: " + filePath);
        }
        try {
            m_data = nlohmann::json::parse(f);
        } catch (const std::exception& e) {
            throw std::runtime_error("[quantum::Config] Parse error in " + filePath + ": " + e.what());
        }
        startWatcher();
    }

    Config::~Config() {
        m_stopWatcher = true;
        // CLEAN SHUTDOWN:
        // Closing the file descriptor will force read() to return -1 in the watcher thread
        if (m_inotifyFd >= 0) {
            inotify_rm_watch(m_inotifyFd, m_watchFd);
            close(m_inotifyFd);
            m_inotifyFd = -1;
        }
        if (m_watcherThread.joinable()) {
            m_watcherThread.join(); // Now we can safely wait for it
        }
    }

    void Config::startWatcher() {
        // Initialize inotify and store the file descriptor
        m_inotifyFd = inotify_init();
        if (m_inotifyFd < 0) return;
        m_watchFd = inotify_add_watch(m_inotifyFd, m_filePath.c_str(), IN_CLOSE_WRITE);
        if (m_watchFd < 0) {
            close(m_inotifyFd);
            m_inotifyFd = -1;
            return;
        }
        m_watcherThread = std::thread([this]() {
            char buffer[1024];
            while (!m_stopWatcher) {
                // This read() blocks until a file event OR until close(m_inotifyFd) is called
                const ssize_t length = read(m_inotifyFd, buffer, sizeof(buffer));
                if (length < 0) {
                    // If fd was closed by the destructor, we exit the loop
                    break;
                }
                if (length > 0) {
                    reload();
                    notifyAll();
                }
            }
        });
    }

    void Config::reload() {
        if (std::ifstream f(m_filePath); f.is_open()) {
            std::unique_lock lock(m_mutex);
            try {
                m_data = nlohmann::json::parse(f);
            } catch (const std::exception& e) {
                std::cerr << "[quantum::Config] Reload parse error: " << e.what() << std::endl;
            }
        }
    }

    void Config::save() const {
        // Use a shared lock to read m_data, but file writing is atomic at OS level
        std::shared_lock lock(m_mutex);
        if (std::ofstream f(m_filePath); f.is_open()) {
            f << m_data.dump(4);
            f.close();
        } else {
            std::cerr << "[quantum::Config] Failed to save configuration to: " << m_filePath << std::endl;
        }
    }

    void Config::notifyAll() const {
        std::shared_lock lock(m_mutex);
        for (const auto& callback : m_callbacks) {
            callback(*this);
        }
    }
}
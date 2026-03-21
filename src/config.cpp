#include <quantum/config.hpp>
#include <sys/inotify.h>
#include <unistd.h>
#include <stdexcept>
#include <algorithm>

quantum::Config::Config(const std::string& filePath) : m_filePath(filePath) {
    std::ifstream f(m_filePath);
    if (!f.is_open()) {
        throw std::runtime_error("[quantum::Config] Could not open config file: " + filePath);
    }
    try {
        m_data = nlohmann::json::parse(f);
    } catch (const std::exception& e) {
        throw std::runtime_error("[quantum::Config] Parse error in " + filePath + ": " + e.what());
    }
}

quantum::Config::~Config() {
    stopWatcher();
}

size_t quantum::Config::onChange(const onConfigChanged& callback) {
    std::unique_lock lock(m_mutex);
    const size_t currentId = m_nextId++;
    m_callbacks.push_back({currentId, callback});
    if (!m_watcherThread.joinable()) startWatcher();
    return currentId;
}

void quantum::Config::unsubscribe(size_t id) {
    bool shouldStop = false;
    {
        std::unique_lock lock(m_mutex);
        m_callbacks.erase(
            std::remove_if(m_callbacks.begin(), m_callbacks.end(),
                           [id](const CallbackEntry& entry) { return entry.id == id; }),
            m_callbacks.end()
        );
        if (m_callbacks.empty()) {
            shouldStop = true;
        }
    }
    if (shouldStop) {
        stopWatcher();
    }
}

bool quantum::Config::exist(const std::string& key) const {
    std::shared_lock lock(m_mutex);
    try {
        const auto ptr = nlohmann::json::json_pointer("/" + key);
        return !m_data.is_null() && m_data.contains(ptr);
    } catch (...) {
        return false;
    }
}

void quantum::Config::startWatcher() {
    if (m_watcherThread.joinable()) return;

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

        while (!m_stopWatcher.load(std::memory_order_acquire)) {
            if (const ssize_t length = read(m_inotifyFd, buffer, sizeof(buffer)); length <= 0)
                continue;

            try {
                std::vector<onConfigChanged> callbacksCopy;
                {
                    std::shared_lock lock(m_mutex);
                    for (const auto& [id, callback] : m_callbacks)
                        if (callback) callbacksCopy.push_back(callback);
                }

                for (auto& cb : callbacksCopy) {
                    if (m_stopWatcher.load(std::memory_order_acquire)) break;
                    cb(*this);
                }
            } catch (const std::exception& e) {
                std::cerr << "[quantum::Config] Watcher error: " << e.what() << std::endl;
            } catch (...) {
                std::cerr << "[quantum::Config] Watcher unknown error" << std::endl;
            }
        }
    });
}

void quantum::Config::stopWatcher() {
    m_stopWatcher.store(true, std::memory_order_release);
    if (m_inotifyFd >= 0) {
        if (m_watchFd >= 0) inotify_rm_watch(m_inotifyFd, m_watchFd);
        close(m_inotifyFd);
        m_inotifyFd = -1;
        m_watchFd = -1;
    }
    if (m_watcherThread.joinable()) m_watcherThread.join();
}

void quantum::Config::reload() {
    if (std::ifstream f(m_filePath); f.is_open()) {
        std::unique_lock lock(m_mutex);
        try {
            m_data = nlohmann::json::parse(f);
        } catch (const std::exception& e) {
            std::cerr << "[quantum::Config] Reload parse error: " << e.what() << std::endl;
        }
    }
}

void quantum::Config::save() const {
    std::shared_lock lock(m_mutex);
    if (std::ofstream f(m_filePath); f.is_open()) {
        f << m_data.dump(4);
    } else {
        std::cerr << "[quantum::Config] Failed to save configuration to: " << m_filePath << std::endl;
    }
}

void quantum::Config::notifyAll() const {
    std::vector<onConfigChanged> callbacksCopy;
    {
        std::shared_lock lock(m_mutex);
        for (const auto& [id, callback] : m_callbacks)
            if (callback) callbacksCopy.push_back(callback);
    }

    for (auto& cb : callbacksCopy) {
        try {
            cb(*this);
        } catch (const std::exception& e) {
            std::cerr << "[quantum::Config] Callback error: " << e.what() << std::endl;
        } catch (...) {
            std::cerr << "[quantum::Config] Unknown callback error" << std::endl;
        }
    }
}
#pragma once

#include <functional>
#include <string>
#include <vector>
#include <shared_mutex>
#include <thread>
#include <atomic>
#include <fstream>
#include <iostream>
#include <mutex>
#include <optional>
#include <nlohmann/json.hpp>

namespace quantum {

class Config {
public:
    using onConfigChanged = std::function<void(const Config&)>;

    Config() = delete;
    explicit Config(const std::string& filePath);
    ~Config();

    size_t onChange(const onConfigChanged& callback);
    void unsubscribe(size_t id);
    bool exist(const std::string& key) const;

    template <typename T>
    [[nodiscard]] T get(const std::string& key, const T& defaultValue) const {
        std::shared_lock lock(m_mutex);
        try {
            if (const auto ptr = nlohmann::json::json_pointer("/" + key); !m_data.is_null() && m_data.contains(ptr)) {
                return m_data[ptr].get<T>();
            }
        } catch (const std::exception& e) {
            std::cerr << "[quantum::Config] Get error for key: " << key
                      << " - " << e.what() << std::endl;
        }
        return defaultValue;
    }

    template <typename T>
    [[nodiscard]] std::optional<T> get(const std::string& key) const {
        std::shared_lock lock(m_mutex);
        try {
            const auto ptr = nlohmann::json::json_pointer("/" + key);
            if (!m_data.is_null() && m_data.contains(ptr)) {
                return m_data[ptr].get<T>();
            }
        } catch (const std::exception& e) {
            std::cerr << "[quantum::Config] Get error for key: " << key
                      << " - " << e.what() << std::endl;
        }
        return std::nullopt;
    }

    template <typename T>
    void set(const std::string& key, const T& value) {
        {
            std::unique_lock lock(m_mutex);
            try {
                const auto ptr = nlohmann::json::json_pointer("/" + key);
                m_data[ptr] = value;
            } catch (const std::exception& e) {
                std::cerr << "[quantum::Config] Set error for key: " << key
                          << " - " << e.what() << std::endl;
                return;
            }
        }
        save();
        notifyAll();
    }

private:
    struct CallbackEntry {
        size_t id;
        onConfigChanged callback;
    };

    void startWatcher();
    void stopWatcher();
    void reload();
    void save() const;
    void notifyAll() const;

    nlohmann::json m_data;
    const std::string m_filePath;
    std::vector<CallbackEntry> m_callbacks;
    size_t m_nextId{0};
    mutable std::shared_mutex m_mutex;

    std::thread m_watcherThread;
    std::atomic<bool> m_stopWatcher{false};
    int m_inotifyFd{-1};
    int m_watchFd{-1};
};

} // namespace quantum
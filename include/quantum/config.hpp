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
#include <nlohmann/json.hpp>

namespace quantum {
    class Config {
    public:
        using OnConfigChanged = std::function<void(const Config&)>;

        Config() = delete;
        explicit Config(const std::string& filePath);
        ~Config();

        void onChange(const OnConfigChanged& callback) {
            std::unique_lock lock(m_mutex);
            m_callbacks.push_back(callback);
        }

        template <typename T>
        [[nodiscard]] T get(const std::string& key, const T& defaultValue) const {
            std::shared_lock lock(m_mutex);
            try {
                if (const auto ptr = nlohmann::json::json_pointer("/" + key); !m_data.is_null() && m_data.contains(ptr)) {
                    return m_data[ptr].get<T>();
                }
            } catch (const std::exception& e) {
                std::cerr << "[quantum::Config] Get error for key: " << key << " - " << e.what() << std::endl;
            }
            return defaultValue;
        }

        template <typename T>
        void set(const std::string& key, const T& value) {
            {
                std::unique_lock lock(m_mutex);
                try {
                    const auto ptr = nlohmann::json::json_pointer("/" + key);
                    m_data[ptr] = value;
                } catch (const std::exception& e) {
                    std::cerr << "[quantum::Config] Set error for key: " << key << " - " << e.what() << std::endl;
                    return;
                }
            }
            save();
        }

    private:
        void startWatcher();
        void reload();
        void save() const;
        void notifyAll() const;

        nlohmann::json m_data;
        const std::string m_filePath; // Path is immutable after construction
        std::vector<OnConfigChanged> m_callbacks;

        mutable std::shared_mutex m_mutex;
        std::thread m_watcherThread;
        std::atomic<bool> m_stopWatcher{false};
        int m_inotifyFd{-1}; // File descriptor for inotify
        int m_watchFd{-1};   // Watch descriptor
    };
}
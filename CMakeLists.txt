cmake_minimum_required(VERSION 3.10)

project(quantum-lib
        VERSION 1.0.0
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(spdlog REQUIRED)
find_package(nlohmann_json REQUIRED)

configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/include/quantum/version.hpp.in
        ${CMAKE_CURRENT_BINARY_DIR}/generated/quantum/version.hpp
)

add_library(quantum SHARED
        include/quantum/server/server.hpp
        include/quantum/logger.hpp
        include/quantum/config.hpp
        include/quantum/server/status.hpp
        src/config.cpp
        include/quantum/constants.hpp
        include/quantum/system.hpp
)

target_link_libraries(quantum PUBLIC
        spdlog::spdlog
        nlohmann_json::nlohmann_json
)

target_include_directories(quantum PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>
        $<INSTALL_INTERFACE:include>
)

set_target_properties(quantum PROPERTIES OUTPUT_NAME "quantum")

# --- Installation ---

install(TARGETS quantum
        EXPORT quantum-targets
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
        RUNTIME DESTINATION bin
)

install(DIRECTORY include/quantum/
        DESTINATION include/quantum
        FILES_MATCHING PATTERN "*.hpp"
)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/generated/quantum/version.hpp
        DESTINATION include/quantum)

install(EXPORT quantum-targets
        FILE quantumConfig.cmake
        NAMESPACE quantum::
        DESTINATION lib/cmake/quantum
)
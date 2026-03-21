cmake_minimum_required(VERSION 3.10)

project(quantum-lib
        VERSION 1.0.2
        LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(spdlog REQUIRED)
find_package(Poco REQUIRED COMPONENTS Net NetSSL Crypto Util Foundation)
find_package(nlohmann_json REQUIRED)

configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/include/quantum/version.hpp.in
        ${CMAKE_CURRENT_BINARY_DIR}/generated/quantum/version.hpp
)

add_library(quantum SHARED
        # Headers
        include/quantum/server/server.hpp
        include/quantum/logger.hpp
        include/quantum/config.hpp
        include/quantum/server/status.hpp
        include/quantum/constants.hpp
        include/quantum/system.hpp
        include/quantum/security/password_verifier.hpp

        # Sources
        src/config.cpp
        src/logger.cpp
        src/system.cpp
        src/security/password_verifier.cpp
        src/server/server.cpp
        src/server/status.cpp
        include/quantum/server/reqres.hpp
        include/quantum/server/factory.hpp
        include/quantum/server/reqres/rest_https_server.hpp
        src/server/reqres/rest_https_server.cpp
        include/quantum/server/reqres/handler_factory.hpp
)

set_target_properties(quantum PROPERTIES
        OUTPUT_NAME "quantum"
        EXPORT_NAME quantum
)

target_include_directories(quantum PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(quantum PUBLIC
        crypt
        spdlog::spdlog
        Poco::NetSSL
        Poco::Net
        Poco::Crypto
        Poco::Util
        Poco::Foundation
        nlohmann_json::nlohmann_json
)

include(CMakePackageConfigHelpers)
set(CONFIG_INSTALL_DIR lib/cmake/quantum)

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

install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/generated/quantum/version.hpp
        DESTINATION include/quantum
)

install(EXPORT quantum-targets
        FILE quantum-targets.cmake
        NAMESPACE quantum::
        DESTINATION ${CONFIG_INSTALL_DIR}
)

configure_package_config_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/cmake/quantumConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/quantumConfig.cmake
        INSTALL_DESTINATION ${CONFIG_INSTALL_DIR}
)

write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/quantumConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY AnyNewerVersion
)

install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/quantumConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/quantumConfigVersion.cmake
        DESTINATION ${CONFIG_INSTALL_DIR}
)
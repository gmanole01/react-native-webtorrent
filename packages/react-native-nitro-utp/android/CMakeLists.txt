project(NitroUtp)
cmake_minimum_required(VERSION 3.9.0)

set(PACKAGE_NAME NitroUtp)
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_CXX_STANDARD 20)

# Enable Raw Props parsing in react-native (for Nitro Views)
add_compile_options(-DRN_SERIALIZABLE_STATE=1)

# Define C++ library and add all sources
add_library(${PACKAGE_NAME} SHARED
        src/main/cpp/cpp-adapter.cpp
        ../cpp/HybridNitroUtp.cpp
        ../cpp/HybridNitroUtp.hpp
        ../cpp/HybridNitroUtpDriver.cpp
        ../cpp/HybridNitroUtpDriver.hpp
        ../cpp/HybridNitroUtpConnectionDriver.cpp
        ../cpp/HybridNitroUtpConnectionDriver.hpp

        # libutp
        ../deps/libutp/utp_api.cpp
        ../deps/libutp/utp_callbacks.cpp
        ../deps/libutp/utp_callbacks.h
        ../deps/libutp/utp_hash.cpp
        ../deps/libutp/utp_hash.h
        ../deps/libutp/utp_internal.cpp
        ../deps/libutp/utp_internal.h
        ../deps/libutp/utp_packedsockaddr.cpp
        ../deps/libutp/utp_packedsockaddr.h
        ../deps/libutp/utp_templates.h
        ../deps/libutp/utp_types.h
        ../deps/libutp/utp_utils.cpp
        ../deps/libutp/utp_utils.h
        ../deps/libutp/utp.h
        ../deps/libutp/libutp_inet_ntop.h
)

# Add Nitrogen specs :)
include(${CMAKE_SOURCE_DIR}/../nitrogen/generated/android/NitroUtp+autolinking.cmake)

# Set up local includes
include_directories(
        "src/main/cpp"
        "../cpp"
)

# libutp
include_directories(
        "../deps/libutp"
)

find_library(LOG_LIB log)

# Link all libraries together
target_link_libraries(
        ${PACKAGE_NAME}
        ${LOG_LIB}
        android # <-- Android core
)

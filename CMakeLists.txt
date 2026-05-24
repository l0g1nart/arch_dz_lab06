cmake_minimum_required(VERSION 3.14)
project(events_bus CXX)

set(CMAKE_CXX_STANDARD 20)

set(USERVER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/userver")

set(USERVER_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(USERVER_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(USERVER_FEATURE_RABBITMQ ON CACHE BOOL "" FORCE)
set(USERVER_DOWNLOAD_PACKAGES ON CACHE BOOL "" FORCE)
set(USERVER_DOWNLOAD_PACKAGE_AMQPCPP ON CACHE BOOL "" FORCE)

add_subdirectory(
    "${USERVER_DIR}"
    "${CMAKE_CURRENT_BINARY_DIR}/userver"
)

add_executable(
    ${PROJECT_NAME}
    src/main.cpp
    src/rabbit_setup.cpp
    src/event_publisher.cpp
    src/consumers.cpp
    src/publish_handler.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(${PROJECT_NAME} PRIVATE userver::core userver::rabbitmq)

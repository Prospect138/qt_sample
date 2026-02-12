cmake_minimum_required(VERSION 3.14)
project(MyQtProject)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
find_package(Qt6 COMPONENTS Core Widgets Network REQUIRED)

set(SERVER_DIR ${CMAKE_CURRENT_SOURCE_DIR}/server)
set(CLIENT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/client)
set(SOURCES_SERVER
    ${SERVER_DIR}/main.cpp
    ${SERVER_DIR}/server_window.cpp
    ${SERVER_DIR}/server_logic.cpp
)

set(SOURCES_CLIENT
    ${CLIENT_DIR}/main.cpp
    ${CLIENT_DIR}/client.cpp
)
add_executable(QtServer ${SOURCES_SERVER})
add_executable(QtClient ${SOURCES_CLIENT})

target_link_libraries(QtServer Qt6::Core Qt6::Widgets Qt6::Network)
target_link_libraries(QtClient Qt6::Core Qt6::Widgets Qt6::Network)
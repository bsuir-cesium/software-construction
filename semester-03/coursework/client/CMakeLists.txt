cmake_minimum_required(VERSION 3.10)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CLIENT_SOURCES
    src/main.cpp
    src/client.cpp
    src/login_widget.cpp
    src/chat_list_widget.cpp
    src/chat_view_widget.cpp
    src/message_widget.cpp
)

set(CLIENT_HEADERS
    include/client.hpp
    include/login_widget.hpp
    include/chat_list_widget.hpp
    include/chat_view_widget.hpp
    include/message_widget.hpp
)

add_executable(client ${CLIENT_SOURCES} ${CLIENT_HEADERS})

target_link_libraries(client
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
)

target_include_directories(client PRIVATE include)

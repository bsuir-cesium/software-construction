cmake_minimum_required(VERSION 3.10)
project(TCPMessengerServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCE_FILES
    src/main.cpp
    src/server.cpp
    src/client_handler.cpp
    src/message_handler.cpp
    src/storage_manager.cpp
    src/json_utils.cpp
    src/connection_manager.cpp
)

set(HEADER_FILES
    include/server.hpp
    include/client_handler.hpp
    include/message_handler.hpp
    include/storage_manager.hpp
    include/json_utils.hpp
    include/session.hpp
    include/user.hpp
    include/chat.hpp
    include/message.hpp
    include/connection_manager.hpp
)

add_executable(server ${SOURCE_FILES} ${HEADER_FILES})

target_include_directories(server PRIVATE include)

if(UNIX AND NOT APPLE)
    target_link_libraries(server crypt)
endif()

if(APPLE)
    target_link_libraries(server)
endif()

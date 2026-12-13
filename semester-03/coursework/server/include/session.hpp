#ifndef SESSION_HPP
#define SESSION_HPP

#include "user.hpp"

struct Session {
    int socket_fd;
    User user;
    bool is_authenticated;

    Session(int fd) : socket_fd(fd), is_authenticated(false) {}
};

#endif

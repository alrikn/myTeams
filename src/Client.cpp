/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Client
*/

#include "Client.hpp"
#include <cstring>
#include <filesystem>
#include <iostream>
#include <unistd.h>

Client::~Client()
{
    std::cout << "client = \"" << username << "\" has disconnected" << std::endl;
    send_reply(control_fd, 221, "Service closing control connection.");
    close(control_fd);
}

void Client::send_reply(int fd, int code, const std::string &message)
{
    std::ostringstream oss;
    oss << code << " " << message << "\r\n";
    std::string reply = oss.str();
    long total = 0;
    long len = reply.size();

    while (total < len) { //if write can't do it alla at once, break the mess up
        long n = write(fd, reply.c_str() + total, len - total);
        if (n <= 0)
            break;
        total += n;
    }
}

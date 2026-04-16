/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Connexion
*/

#include "ClientManager.hpp"
#include <cstring>
#include <iostream>
#include <sstream>
#include <unistd.h>
#include "Map.hpp"

Connexion::~Connexion()
{
    std::cout << "client has disconnected" << std::endl;
    //send_reply(LOGOUT_SUCCESS, session.uuid_str + "|" + session.username);
    if (control_fd >= 0)
        close(control_fd);
}

void Connexion::send_reply(int code, const std::string &message)
{
    std::ostringstream oss;
    oss << code << " " << message << "\r\n";
    std::string reply = oss.str();
    long total = 0;
    long len = reply.size();

    while (total < len) { //if write can't do it alla at once, break the mess up
        long n = write(control_fd, reply.c_str() + total, len - total);
        if (n <= 0)
            break;
        total += n;
    }
}

/*
void Connexion::reset_data_state()
{
    if (data_fd != -1) {
        close(data_fd);
        data_fd = -1;
    }
    if (pasv_listen_fd != -1) {
        close(pasv_listen_fd);
        pasv_listen_fd = -1;
    }
    data_mode = DataMode::NONE;
}
*/
bool Connexion::is_logged_in()
{
    if (!logged_in) {
        send_reply(NEEDS_LOGIN, "User not logged in.");
    }
    return logged_in;
}

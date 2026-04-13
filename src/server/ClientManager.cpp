/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Connexion
*/

#include "ClientManager.hpp"
#include <cstring>
#include <filesystem>
#include <iostream>
#include <unistd.h>

Connexion::~Connexion()
{
    std::cout << "client = \"" << username << "\" has disconnected" << std::endl;
    send_reply(control_fd, 221, "Service closing control connection.");
    close(control_fd);
}

void Connexion::send_reply(int fd, int code, const std::string &message)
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
        send_reply(control_fd, 530, "User not logged in.");
    }
    return logged_in;
}


/*

bool Connexion::prepare_send()
{
    if (!is_logged_in())
        return false;
    if (data_mode == DataMode::NONE) {
        send_reply(control_fd, 425, "Use PORT or PASV first.");
        return false;
    }

    if (data_mode == DataMode::PASSIVE) {
        data_fd = accept(pasv_listen_fd, nullptr, nullptr);
    }

    if (data_mode == DataMode::ACTIVE) {
        //creat socket
        data_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (data_fd < 0) {
            send_reply(control_fd, 425, "Can't open data connection (socket).");
            return false;
        }

        if (connect(data_fd, reinterpret_cast<sockaddr*>(&active_addr), sizeof(active_addr)) < 0) {
            close(data_fd);
            data_fd = -1;
            send_reply(control_fd, 425, "Can't open data connection.");
            return false;
        }
    }
    if (data_fd < 0) {
        //https://en.wikipedia.org/wiki/List_of_FTP_server_return_codes
        send_reply(control_fd, 520, "Could not succeed in connection");
        return false;
    }
    return true;
}
*/

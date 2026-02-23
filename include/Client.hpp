/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Client
*/

#ifndef INCLUDED_CLIENT_HPP
    #define INCLUDED_CLIENT_HPP


    #include <string>
    #include <vector>
    #include <netinet/in.h>

class Client {
    public:
        Client() = default;
        ~Client();
        //Client(const Client&) = delete;
        //Client& operator=(const Client&) = delete;
        //Client(Client&&) = default;
        //Client& operator=(Client&&) = default;


        int control_fd = -1;
        int data_fd = -1;//open data connection fd (when established)
        int pasv_listen_fd = -1;//passive listen socket (if PASV)
        sockaddr_in pasv_addr{};//bound addr for pasv
        bool logged_in = false;
        std::string username;
        std::string cwd;//current working directory, always inside chroot
        std::string cmd_buffer;//accumulate partial reads until CRLF ? (dunno if needed, might keep doing it the old way)

        void send_reply(int fd, int code, const std::string& message);
};
#endif

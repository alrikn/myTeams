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

enum DataMode {
    NONE,
    ACTIVE,
    PASSIVE
};

class Client {
    public:
        Client() = default;
        ~Client();
        //Client(const Client&) = delete;
        //Client& operator=(const Client&) = delete;
        //Client(Client&&) = default;
        //Client& operator=(Client&&) = default;
        bool logged_in = false;
        std::string username;
        std::string cwd;//current working directory, (we append this to teh ftp_root to get real root)
        std::string ftp_root;
        std::string cmd_buffer;//accumulate partial reads until CRLF ? (dunno if needed, might keep doing it the old way)
        int control_fd = -1;
        int data_fd = -1;//open data connection fd (when established)

        DataMode data_mode = DataMode::NONE;
        //the pasv socket one (that we provide)
        int pasv_listen_fd = -1;//passive listen socket (if PASV)
        sockaddr_in pasv_addr{};//bound addr for pasv

        //active socket (that the client provides)
        sockaddr_in active_addr{};

        void send_reply(int fd, int code, const std::string& message);
        void reset_data_state();
        bool is_logged_in();
        bool prepare_send(); //check if the client is logged in and cecks if client is logged in
};
#endif

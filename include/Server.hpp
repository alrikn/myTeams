/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** Basic server architecture
*/

#ifndef INCLUDED_SERVER_HPP
    #define INCLUDED_SERVER_HPP

    #include <ctime>
    #include <string>
    #include <sys/poll.h>
    #include <unordered_map>
    #include <unordered_set>
    #include <vector>

struct User {
    std::string uuid;
    std::string name;
    int connected_count = 0;
};

struct PrivateMessage {
    std::string sender_uuid;
    std::string receiver_uuid;
    std::string body;
    std::time_t timestamp = 0;
};

struct ClientSession {
    int fd = -1;
    std::string read_buffer;
    std::string logged_user_uuid;
};

class Server {
    public:
        explicit Server(int port);
        ~Server();
        void run();

    private:
        int _server_fd = -1;
        int _port = 0;
        bool _running = true;
        std::vector<pollfd> _fds;
        std::unordered_map<int, ClientSession> _sessions;
        std::unordered_map<std::string, User> _users_by_uuid;
        std::unordered_map<std::string, std::string> _uuid_by_name;
        std::unordered_map<std::string, std::unordered_set<int>> _fds_by_user_uuid;
        std::vector<PrivateMessage> _private_messages;

        int create_server_socket(int port) const;
        void add_poll_fd(int fd);
        void remove_client(int client_fd);
        void on_client_disconnect(ClientSession &session);
        void accept_new_client();
        void handle_client_read(int client_fd);
        void process_client_line(ClientSession &session, const std::string &line);

        void send_line(int fd, const std::string &line) const;
        void send_error(int fd, const std::string &code, const std::string &message = "") const;
        void send_ok(int fd, const std::string &payload) const;

        bool require_login(const ClientSession &session) const;
        User *find_user_by_uuid(const std::string &uuid);
        const User *find_user_by_uuid(const std::string &uuid) const;
        User &get_or_create_user_by_name(const std::string &name);
        static std::string generate_uuid_string();
};

#endif

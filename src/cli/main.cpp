/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** this will be the main file for the cli client,
** it will be responsible for parsing the command line arguments and
** starting the client
*/

#include "CLI.hpp"
#include "Parser.hpp"
#include <arpa/inet.h>
#include <cstdlib>
#include <iostream>
#include <netdb.h>
#include <poll.h>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <unistd.h>

/*
for now this is a very very basic main file that functions essentially just like telnet,
it will connect to the server and then just print whatever the user types,
we will add the parsing and command handling later. also we will need to add client side custom printing given to us by the .so lib
*/


/*
TODO (for nico):
- check command.hpp (for now it is reliant on some other things but i will separate the logic so that you can compile no problem, for now just compile as much as you need to)
- implement the command handling. What does this mean:
    - when a user prints /help (or smth similar) you send HELP (all caps. no reason, i think it just looks better)
    - pre check that they are sending the correct number of arguments. otherwise refuse sending (see args_map in command.hpp)
    - bonus (will need to be done, but not urgent urgent rn): send the arguments as base64 so that i don't get confused by spaces. for example /send works like this:
    /send <receiver_uuid> <message_body>
    but the message body can contain a bunch of spaces, so it would be nice if the client encodes the message body in base64 before sending it to the server, and then the server decodes it before processing it. this way we can easily separate the arguments without worrying about spaces.
    (we can also do this for all arguments, but for now i think just doing it for the message body is fine)

- make sure you use the stuff in logging_client.h to print both responses and requests

    if you need anything specific, feel free to ask

    RETURN VALUE
    - Check if its an error. If so, print the corresponding error statement from logging_client.h.
    - Do a map with the functions from the logging_client.h. It takes as a key the return value.
*/

std::string read_server_line(int fd)
{
    std::string line;
    ssize_t bytes;
    char c;

    while (true) {
        bytes = recv(fd, &c, 1, 0);
        if (bytes <= 0 || bytes == '\n')
            break;
    }
    return line;
}

std::string rebuild_line(ParsedCommand &parsed)
{
    std::string line;

    line = parsed.command;
    return line;
}

//done by gibiddy, remove when we have smth better
int telnet_emulator(char *ip_str, char *port_str)
{
    int client_fd = -1;
    addrinfo hints{};
    addrinfo *result = nullptr;

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    // resolve both numeric ips and hostnames just making sure it works with the moli
    int gai_ret = getaddrinfo(ip_str, port_str, &hints, &result);
    if (gai_ret != 0) {
        std::cerr << "getaddrinfo: " << gai_strerror(gai_ret) << std::endl;
        return 84;
    }

    // trying each resolved adress until one works
    for (addrinfo *it = result; it != nullptr; it = it->ai_next) {
        client_fd = socket(it->ai_family, it->ai_socktype, it->ai_protocol);
        if (client_fd < 0)
            continue;
        if (connect(client_fd, it->ai_addr, it->ai_addrlen) == 0)
            break;
        close(client_fd);
        client_fd = -1;
    }

    freeaddrinfo(result);
    if (client_fd < 0) {
        perror("connect");
        return 84;
    }

    std::cout << "Connected to " << ip_str << ":" << port_str << std::endl;

    bool should_exit = false;

    while (true) {
        // MOULI expects a poll based client loop: monitor stdin and socket in one wait
        pollfd fds[2] = {
            {STDIN_FILENO, POLLIN | POLLHUP, 0},
            {client_fd, POLLIN | POLLHUP | POLLERR | POLLNVAL, 0}
        };

        if (poll(fds, 2, -1) < 0) {
            perror("poll");
            break;
        }

        // explicitly handle socket hangup/error so we don't keep looping on a dead fd
        if (fds[1].revents & (POLLHUP | POLLERR | POLLNVAL))
            break;

        // User input
        if (fds[0].revents & POLLIN) {
            std::string line;
            if (!std::getline(std::cin, line)) {
                // piped input reached eof
                should_exit = true;
            } else {
                line += "\r\n";
                send(client_fd, line.c_str(), line.size(), 0);
            }
        }

        if (fds[0].revents & POLLHUP) {
            // some env signals eof as POLLHUP without POLLIN just in case
            should_exit = true;
        }

        // Server response
        if (fds[1].revents & POLLIN) {
            char buffer[1024];
            ssize_t bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

            if (bytes <= 0) {
                std::cout << "Connection closed by server" << std::endl;
                break;
            }

            buffer[bytes] = '\0';
            Response res = parse_response(buffer);
            handle_response(res);
        }

        if (should_exit)
            break;
    }

    close(client_fd);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        std::cout << "USAGE: " << argv[0] << " ip port" << std::endl;
        return 84;
    }

    init_response_handlers();
    return telnet_emulator(argv[1], argv[2]);
}
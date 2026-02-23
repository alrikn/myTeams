/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** command_helper
*/

#include "Client.hpp"
#include "Server.hpp"
#include <cstring>
#include <netinet/in.h>
#include <unistd.h>

/*
returns listenfd and its addr
*/
std::tuple<int, sockaddr_in> handle_pasv_socket(int control_fd)
{
    std::tuple<int, sockaddr_in> result;
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0); //brand new pasv socket
    if (listen_fd < 0)
        throw std::runtime_error("pasv socket");

    sockaddr_in addr{};
    socklen_t len = sizeof(addr);

    //instead of passing around the sockaddr of the socket we can directly get it from the fd of control
    getsockname(control_fd, (sockaddr *)&addr, &len);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(0);//thats to make it choose any free port

    if (bind(listen_fd, (sockaddr *)&addr, sizeof(addr)) < 0)//bind the socket to the same ip of the control just with a different port
        throw std::runtime_error("pasv bind");

    if (listen(listen_fd, 1) < 0) //set the socket to be able to recv input ()queue of 1
        throw std::runtime_error("pasv listen");

    //thats to get the chosen port
    //u would think that htons actually assignes the port it should use but that actually not the case, it just gives thumbs ip to the bind that it can use whatever
    //so once we call bind, we actually need to update the addr with the command thats actually been chosen
    getsockname(listen_fd, (sockaddr *)&addr, &len);
    //pasv.addr = addr;
    result = {listen_fd, addr};
    return result;
}

/*
this will send the the pasv address to the client so that they can open a connection to it

this is gibiddy code, am too lazy to figure tgis out
*/
void send_pasv_address(Client& client)
{
    uint32_t ip = ntohl(client.pasv_addr.sin_addr.s_addr);
    uint16_t port = ntohs(client.pasv_addr.sin_port);

    int h1 = (ip >> 24) & 0xFF;
    int h2 = (ip >> 16) & 0xFF;
    int h3 = (ip >> 8) & 0xFF;
    int h4 = ip & 0xFF;

    int p1 = port / 256;
    int p2 = port % 256;

    char buffer[256];
    snprintf(buffer, sizeof(buffer),
        "227 Entering Passive Mode (%d,%d,%d,%d,%d,%d)\r\n",
        h1, h2, h3, h4, p1, p2);

    write(client.control_fd, buffer, strlen(buffer));
}

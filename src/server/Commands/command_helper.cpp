/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** command_helper
*/

#include "ClientManager.hpp"
#include "Command.hpp"
#include "Server.hpp"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <netinet/in.h>
#include <dirent.h>
#include <unistd.h>

/*
returns listenfd and its addr
*/
std::tuple<int, sockaddr_in> Command::handle_pasv_socket(int control_fd)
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
void Command::send_pasv_address(Client& client)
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

void Command::ls_helper(std::string workdir_str, Client& client)
{
    DIR* dir = opendir(workdir_str.c_str());
    struct dirent* entry;

    if (!dir) {
        client.send_reply(client.control_fd, 550, "Failed to open directory.");
        client.reset_data_state();
        return;
    }
    while ((entry = readdir(dir)) != nullptr) {
        if (std::string(entry->d_name) == "." ||
            std::string(entry->d_name) == "..")
            continue;

        std::string line = entry->d_name;
        line += "\r\n";

        write(client.data_fd, line.c_str(), line.size());
    }
    closedir(dir);
}

std::filesystem::path Command::resolve_path(
    const std::filesystem::path& ftp_root,
    const std::filesystem::path& cwd,
    const std::filesystem::path& user_path)
{
    std::filesystem::path combined;
    //std::cout << "ftp_root = " << ftp_root << " cwd = " << cwd << " user_path = " << user_path << std::endl;
    //above statement prints: ftp_root = "/home/alrik/Epitech/tek2sem2/my_ftp" cwd = "/" user_path = "src" which is good


    //combined = ftp_root / cwd / user_path; //this always gives me /src, which leads me to beleive that / doesn't actually work like i thought
    //https://stackoverflow.com/questions/55214156/why-does-stdfilesystempathappend-replace-the-current-path-if-p-starts-with stackoverflow explains why
    combined += ftp_root;
    combined += "/";
    combined += cwd;
    combined += "/";
    combined += user_path;
    //std::cout << "path before weakly_canon = " << combined << std::endl;
    return std::filesystem::weakly_canonical(combined); //resolves what it can and still normalizes
}

bool Command::is_inside_root(
    const std::filesystem::path& root,
    const std::filesystem::path& target)
{
    auto root_it = root.begin(); //path components
    auto target_it = target.begin();

    for (; root_it != root.end(); root_it++, target_it++)
    {
        if (target_it == target.end() || *root_it != *target_it)
            return false;
    }
    return true;
}

int Command::check_end_of_file(const char *buffer, const int buffer_size)
{
    for (int i = 0; i < buffer_size; i++) {
        if (buffer[i] == EOF) {
            return i;
        }
    }
    return buffer_size;
}

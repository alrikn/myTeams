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

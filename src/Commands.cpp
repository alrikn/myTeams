/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Commands
*/

#include "Client.hpp"
#include "Server.hpp"
#include "Parser.hpp"
#include <algorithm>
#include <cstdio>
#include <iterator>
#include <string>
#include <unistd.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "Command.hpp"

void Command::execute_command(Server& server, Client& client, const std::string line)
{
    parse_command(*this, line);
    if (cmd != Cmd::UNKNOWN)
        std::cout << "[" << command_str << "]" << std::endl;
    else
        std::cout << "Unknown command = " << line << std::endl;
    switch (cmd) {
        case Cmd::NOOP:
            handle_NOOP(client);
            break;
        case Cmd::QUIT:
            handle_QUIT(server, client);
            break;
        case Cmd::USER:
            handle_USER(client, arg);
            break;
        case Cmd::PASS:
            handle_PASS(client, arg);
            return;
        case Cmd::PWD:
            handle_PWD(client);
            break;
        case Cmd::PASV:
            handle_PASV(client);
            break;
        case Cmd::LIST:
            handle_LIST(client);
            break;
        case Cmd::CWD:
            handle_CWD(client, arg);
            break;
        case Cmd::DELE:
            handle_DELE(client, arg);
            break;
        case Cmd::CDUP:
            handle_CDUP(client);
            break;
        case Cmd::RETR:
            handle_RETR(client, arg);
            break;
        //case Cmd::PORT:
        //case Cmd::HELP:
        //case Cmd::STOR:
        //case Cmd::UNKNOWN:
        default:
            client.send_reply(client.control_fd, 500, "Command not implemented.");
            break;
        }
}

void handle_USER(Client& client, const std::string& arg)
{
    //we check what the user is in pass
    if (arg.empty()) {
        client.send_reply(client.control_fd, 501, "Syntax error in parameters.");
        return;
    }

    client.username = arg;
    client.logged_in = false;

    client.send_reply( client.control_fd, 331, "User name okay, need password." );
}

void handle_PASS(Client& client, const std::string& arg)
{
    if (client.username.empty()) {
        client.send_reply(client.control_fd, 503, "Login with USER first.");
        return;
    }
    std::string temp_user = client.username;
    std::transform(temp_user.begin(), temp_user.end(), temp_user.begin(), ::toupper);
    if (temp_user == "ANONYMOUS") {
        client.logged_in = true;
        client.cwd = ".";
        client.send_reply(client.control_fd, 230, "Login successful.");
    } else {
        client.send_reply(client.control_fd, 530, "Login incorrect.");
    }
}

void handle_NOOP(Client& client)
{
    client.send_reply(client.control_fd, 200, "Command okay.");
}

void handle_QUIT(Server& server, Client& client)
{
    //have destructor of cliebt send reply
    //client.send_reply(client.control_fd, 221, "Service closing control connection.");
    server.remove_client(client.control_fd);
    //client.~Client();
}

void handle_PWD(Client& client)
{
    if (!client.logged_in) {
        client.send_reply(client.control_fd, 530, "User not logged in.");
        return;
    }
    std::string printed_path;
    if (client.cwd == ".")
        printed_path = "/";
    else
        printed_path = "/" + client.cwd;
    std::string reply = "\"" + printed_path + "\" created.";
    client.send_reply(client.control_fd, 257, reply);
}

void handle_PASV(Client& client)
{
    if (!client.is_logged_in())
        return;

    auto [listen_fd, listen_addr] = handle_pasv_socket(client.control_fd);
    client.pasv_listen_fd = listen_fd;
    client.pasv_addr = listen_addr;
    client.data_mode = DataMode::PASSIVE;
    send_pasv_address(client);
}

void handle_LIST(Client& client)
{
    if (!client.prepare_send())
        return;

    // 150 = File status okay; about to open data connection
    client.send_reply(client.control_fd, 150, "Here comes the directory listing.");
    std::string workdir_str = client.ftp_root + "/" + client.cwd; //real workdir + what the client thinks is his workdir
    ls_helper(workdir_str, client);

    client.reset_data_state();

    // 226 = Closing data connection
    client.send_reply(client.control_fd, 226, "Directory send OK.");
}

void handle_CWD(Client& client, const std::string& arg)
{
    if (!client.is_logged_in())
        return;
    auto root = std::filesystem::canonical(client.ftp_root);
    auto resolved = resolve_path(root, client.cwd, arg);

    if (!std::filesystem::exists(resolved) ||
        !std::filesystem::is_directory(resolved) ||
        !is_inside_root(root, resolved)) {
        //std::cout << "could not resolve path = " << resolved.c_str() << std::endl;
        client.send_reply(client.control_fd, 550, "Failed to change directory.");
        return;
    }

    client.cwd = std::filesystem::relative(resolved, root).string();
    if (client.cwd.empty())
        client.cwd = ".";

    client.send_reply(client.control_fd, 250, "Directory successfully changed.");
}

void handle_DELE(Client& client, const std::string& arg)
{
    if (!client.is_logged_in())
        return;
    auto root = std::filesystem::canonical(client.ftp_root);
    auto resolved = resolve_path(root, client.cwd, arg);

    if (!std::filesystem::exists(resolved) ||
        std::filesystem::is_directory(resolved) ||
        !is_inside_root(root, resolved)) {
        //std::cout << "could not resolve path = " << resolved.c_str() << std::endl;
        client.send_reply(client.control_fd, 550, "File unavailable");
        return;
    }
    std::string relative_path = std::filesystem::relative(resolved, root).string();
    int status = remove(relative_path.c_str());
    //std::string response = "Failed to delete file with perror"

    if (status != 0) {
        client.send_reply(client.control_fd, 550, "Failed to delete file.");
        perror(relative_path.c_str());
        return;
    }

    client.send_reply(client.control_fd, 250, "File successfully deleted.");
}

void handle_CDUP(Client& client)
{
    if (!client.is_logged_in())
        return;
    auto root = std::filesystem::canonical(client.ftp_root);
    auto resolved = resolve_path(root, client.cwd, "..");

    if (!std::filesystem::exists(resolved) ||
        !std::filesystem::is_directory(resolved) ||
        !is_inside_root(root, resolved)) {
        //std::cout << "could not resolve path = " << resolved.c_str() << std::endl;
        client.send_reply(client.control_fd, 550, "Failed to change directory.");
        return;
    }

    client.cwd = std::filesystem::relative(resolved, root).string();
    if (client.cwd.empty())
        client.cwd = ".";

    client.send_reply(client.control_fd, 250, "Directory successfully changed.");
}

//https://cr.yp.to/ftp/retr.html
void handle_RETR(Client& client, const std::string& arg)
{
    if (!client.prepare_send())
        return;
    client.send_reply(client.control_fd, 150, "Here comes the file");
    auto root = std::filesystem::canonical(client.ftp_root);
    auto resolved = resolve_path(root, client.cwd, arg);

    if (!std::filesystem::exists(resolved) ||
        std::filesystem::is_directory(resolved) ||
        !is_inside_root(root, resolved)) {
        //std::cout << "could not resolve path = " << resolved.c_str() << std::endl;
        client.send_reply(client.control_fd, 550, "Failed to find file");
        return;
    }
    std::string file_path = std::filesystem::relative(resolved, root).string();

    //TODO read the entire file and write it to client.data_fd
    int file_fd = open(resolved.c_str(), O_RDONLY);
    char buffer[1026] = {0}; //apparently write can sometimes be a bit sketchy with large sizes so we're staying safe with a small amount

    if (file_fd < 0) {
        client.send_reply(client.control_fd, 451, "Failed to open file");
        return;
    }
    long read_size = read(file_fd, buffer, std::size(buffer));
    while (read_size > 0) {
        long write_amount = write(client.data_fd, buffer, read_size);
        if (write_amount < read_size) {
            client.send_reply(client.control_fd, 426, "Connexion broke");
            break;
        }
        read_size = read(file_fd, buffer, std::size(buffer));
    }

    client.reset_data_state();

    // 226 = Closing data connection
    client.send_reply(client.control_fd, 226, "file sent ok");
}

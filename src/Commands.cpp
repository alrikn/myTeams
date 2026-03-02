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
#include <arpa/inet.h>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <iterator>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "Command.hpp"
#include <fstream>
#include <iostream>

void Command::execute_command(Server& the_server, Client& the_client, const std::string line)
{
    parse_command(*this, line);
    if (cmd != Cmd::UNKNOWN && arg != "")
        std::cout << "[" << command_str << "]" << " arg = \"" << arg << "\"" << std::endl;
    else if (cmd != Cmd::UNKNOWN && arg == "")
        std::cout << "[" << command_str << "]" << std::endl;
    else
        std::cout << "Unknown command = " << line << std::endl;

    server = &the_server;
    client = &the_client;

    if (cmd == Cmd::UNKNOWN) {
        client->send_reply(client->control_fd, 500, "Command not recognised.");
        return;
    }

    auto it = handlers.find(cmd);
    if (it != handlers.end()) {
        (this->*(it->second))();
    } else {
        client->send_reply(client->control_fd, 500, "Command not implemented.");
    }
}

void Command::handle_USER()
{
    //we check what the user is in pass
    if (arg.empty()) {
        client->send_reply(client->control_fd, 501, "Syntax error in parameters.");
        return;
    }

    client->username = arg;
    client->logged_in = false;

    client->send_reply( client->control_fd, 331, "User name okay, need password." );
}

void Command::handle_PASS()
{
    if (client->username.empty()) {
        client->send_reply(client->control_fd, 503, "Login with USER first.");
        return;
    }
    std::string temp_user = client->username;
    std::transform(temp_user.begin(), temp_user.end(), temp_user.begin(), ::toupper);
    if (temp_user == "ANONYMOUS") {
        client->logged_in = true;
        client->cwd = ".";
        client->send_reply(client->control_fd, 230, "Login successful.");
    } else {
        client->send_reply(client->control_fd, 530, "Login incorrect.");
    }
}

void Command::handle_NOOP()
{
    client->send_reply(client->control_fd, 200, "Command okay.");
}

void Command::handle_QUIT()
{
    //have destructor of cliebt send reply
    //client->send_reply(client->control_fd, 221, "Service closing control connection.");
    server->remove_client(client->control_fd);
    //client->~Client();
}

void Command::handle_PWD()
{
    if (!client->logged_in) {
        client->send_reply(client->control_fd, 530, "User not logged in.");
        return;
    }
    std::string printed_path;
    if (client->cwd == ".")
        printed_path = "/";
    else
        printed_path = "/" + client->cwd;
    std::string reply = "\"" + printed_path + "\" created.";
    client->send_reply(client->control_fd, 257, reply);
}

void Command::handle_PASV()
{
    if (!client->is_logged_in())
        return;

    auto [listen_fd, listen_addr] = handle_pasv_socket(client->control_fd);
    client->pasv_listen_fd = listen_fd;
    client->pasv_addr = listen_addr;
    client->data_mode = DataMode::PASSIVE;
    send_pasv_address(*client);
}

//TODO put it in a fork
//TODO: it may sometimes have an argument
void Command::handle_LIST()
{
    pid_t pid = fork();
    if (pid < 0) {
        client->send_reply(client->control_fd, 451, "Failed to fork process.");
        return;
    }
    if (pid == 0) {
        if (!client->prepare_send())
            exit(84);
        // 150 = File status okay; about to open data connection
        client->send_reply(client->control_fd, 150, "Here comes the directory listing.");
        std::string workdir_str = client->ftp_root + "/" + client->cwd; //real workdir + what the client thinks is his workdir
        ls_helper(workdir_str, *client);
        client->reset_data_state();
        exit(0);
    }
    if (pid > 0) {

        int status;
        waitpid(pid, &status, 0); //not getting here, because
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            client->send_reply(client->control_fd, 226, "Directory send OK.");
        } else
            client->send_reply(client->control_fd, 426, "Connection closed; transfer aborted.");
        return;
    }
}

void Command::handle_CWD()
{
    if (!client->is_logged_in())
        return;
    if (argc < 1) {
        client->send_reply(client->control_fd, 550, "cwd must take a path");
        return;
    }
    auto root = std::filesystem::canonical(client->ftp_root);
    auto resolved = resolve_path(root, client->cwd, arg);

    if (!std::filesystem::exists(resolved) ||
        !std::filesystem::is_directory(resolved) ||
        !is_inside_root(root, resolved)) {
        //std::cout << "could not resolve path = " << resolved.c_str() << std::endl;
        client->send_reply(client->control_fd, 550, "Failed to change directory.");
        return;
    }

    client->cwd = std::filesystem::relative(resolved, root).string();
    if (client->cwd.empty())
        client->cwd = ".";

    client->send_reply(client->control_fd, 250, "Directory successfully changed.");
}

void Command::handle_DELE()
{
    if (!client->is_logged_in())
        return;
    auto root = std::filesystem::canonical(client->ftp_root);
    auto resolved = resolve_path(root, client->cwd, arg);

    if (!std::filesystem::exists(resolved) ||
        std::filesystem::is_directory(resolved) ||
        !is_inside_root(root, resolved)) {
        //std::cout << "could not resolve path = " << resolved.c_str() << std::endl;
        client->send_reply(client->control_fd, 550, "File unavailable");
        return;
    }
    std::string relative_path = std::filesystem::relative(resolved, root).string();
    int status = remove(relative_path.c_str());
    //std::string response = "Failed to delete file with perror"

    if (status != 0) {
        client->send_reply(client->control_fd, 550, "Failed to delete file.");
        perror(relative_path.c_str());
        return;
    }

    client->send_reply(client->control_fd, 250, "File successfully deleted.");
}

void Command::handle_CDUP()
{
    if (!client->is_logged_in())
        return;
    auto root = std::filesystem::canonical(client->ftp_root);
    auto resolved = resolve_path(root, client->cwd, "..");

    if (!std::filesystem::exists(resolved) ||
        !std::filesystem::is_directory(resolved) ||
        !is_inside_root(root, resolved)) {
        //std::cout << "could not resolve path = " << resolved.c_str() << std::endl;
        client->send_reply(client->control_fd, 550, "Failed to change directory.");
        return;
    }

    client->cwd = std::filesystem::relative(resolved, root).string();
    if (client->cwd.empty())
        client->cwd = ".";

    client->send_reply(client->control_fd, 250, "Directory successfully changed.");
}

//TODO put it in a fork
//https://cr.yp.to/ftp/retr.html
void Command::handle_RETR()
{
    pid_t pid = fork();
    if (pid < 0) {
        client->send_reply(client->control_fd, 451, "Failed to fork process.");
        return;
    }
    if (pid == 0) {
        if (!client->prepare_send())
            exit(84);
        auto root = std::filesystem::canonical(client->ftp_root);
        auto resolved = resolve_path(root, client->cwd, arg);
        auto perms = std::filesystem::status(resolved).permissions();

        //to check if we can read it
        bool can_read = //(perms & std::filesystem::perms::owner_read)  != std::filesystem::perms::none ||
        //(perms & std::filesystem::perms::group_read)  != std::filesystem::perms::none ||
        (perms & std::filesystem::perms::others_read) != std::filesystem::perms::none;

        if (!std::filesystem::exists(resolved) ||
            std::filesystem::is_directory(resolved) ||
            !is_inside_root(root, resolved) ||
            !can_read) { //thats too check if the path is outside of the ftp_root
            //std::cout << "could not resolve path = " << resolved.c_str() << std::endl;
            client->send_reply(client->control_fd, 550, "Failed to find file");
            return;
        }
        client->send_reply(client->control_fd, 150, "Here comes the file");
        std::string file_path = std::filesystem::relative(resolved, root).string();

        int file_fd = open(resolved.c_str(), O_RDONLY);
        char buffer[1026] = {0}; //apparently write can sometimes be a bit sketchy with large sizes so we're staying safe with a small amount

        if (file_fd < 0) {
            client->send_reply(client->control_fd, 451, "Failed to open file");
            return;
        }
        long read_size = read(file_fd, buffer, std::size(buffer));
        while (read_size > 0) {
            long write_amount = write(client->data_fd, buffer, read_size);
            if (write_amount < read_size) {
                client->send_reply(client->control_fd, 426, "Connexion broke");
                break;
            }
            read_size = read(file_fd, buffer, std::size(buffer));
        }

        client->reset_data_state();
        close(file_fd);
        exit(0);

    }
    if (pid > 0) {

        int status;
        waitpid(pid, &status, 0); //not getting here, because
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            // 226 = Closing data connection
            client->send_reply(client->control_fd, 226, "file sent ok");
        } else
            client->send_reply(client->control_fd, 426, "Connection closed; transfer aborted.");
        return;
    }
}

void Command::handle_HELP()
{

    auto it = help_map.find(arg);
    write(client->control_fd, "214-help message\n ", 19);
    if (it != help_map.end()) {
        write(client->control_fd, it->second.c_str(), it->second.size());
    } else {
        for (auto it: help_map)
            write(client->control_fd, it.second.c_str(), it.second.size());
    }
    client->send_reply(client->control_fd, 214, "Help OK.");
}

//https://stackoverflow.com/questions/29979724/ftp-server-port-command-parsing-issue
void Command::handle_PORT()
{
    if (!client->is_logged_in())
        return;

    int ip[4];
    int port_buffer[2];
    char ip_buffer[50];
    int port;
    //THIS goes PORT (ip1,ip2,ip3,ip4,port*256,+port)
    int num_arg = sscanf(arg.c_str(), "%d,%d,%d,%d,%d,%d", &ip[0],&ip[1],&ip[2],&ip[3], &port_buffer[0],&port_buffer[1]);
    if (num_arg != 6) {
        client->send_reply(client->control_fd, 501, "Syntax error in parameters.");
        return;
    }


    client->active_addr.sin_family = AF_INET;
    snprintf(ip_buffer, sizeof(ip_buffer),"%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
    client->active_addr.sin_addr.s_addr=inet_addr(ip_buffer);

    port = port_buffer[0] * 256;
    port += port_buffer[1];

    client->active_addr.sin_port = htons(port);
    client->data_mode = DataMode::ACTIVE;
    client->send_reply(client->control_fd, 200, "port has been handled");
}

//TODO put it in a fork
void Command::handle_STOR()
{
    pid_t pid = fork();
    if (pid < 0) {
        client->send_reply(client->control_fd, 451, "Failed to fork process.");
        return;
    }
    if (pid == 0) {
        // Child process
        if (!client->prepare_send()) //prepare send now handles active mode
            exit(1);
        std::string file_name = std::filesystem::path(arg).filename();
        auto root = std::filesystem::canonical(client->ftp_root);
        auto resolved = resolve_path(root, client->cwd, file_name);

        if (!is_inside_root(root, resolved)) {
            client->send_reply(client->control_fd, 550, "Invalid file path.");
            client->reset_data_state();
            return;
        }
        const int buffer_size = 2048;
        char buffer[buffer_size];

        std::ofstream file;
        client->send_reply(client->control_fd, 150, "Imminent STOR");
        int file_fd = open(resolved.c_str(), O_WRONLY|O_CREAT|O_TRUNC, 0644); //might need to use O_EXCL so that it doesn't overwrite a prexisting file

        if (file_fd < 0) {
            //making the numbers up
            client->send_reply(client->control_fd, 550, "bad file creation.");
            return;
        }

        long read_size = read(client->data_fd, buffer, std::size(buffer));
        while (read_size > 0) {
            long to_write_amount = check_end_of_file(buffer, read_size); //returns buffer size if no EOF, otherwise return num of char to read
            long write_amount = write(file_fd, buffer, to_write_amount);

            if (write_amount < to_write_amount) {
                client->send_reply(client->control_fd, 426, "Connexion broke");
                break;
            }
            if (to_write_amount < read_size)
                break;
            read_size = read(client->data_fd, buffer, std::size(buffer));
        }
        close(file_fd);
        client->reset_data_state(); //the crash might be because i was not closing before sending response
        exit(0);
    }
    if (pid > 0) {

        int status;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            // 226 = Closing data connection
            client->send_reply(client->control_fd, 226, "file sent ok");
        } else
            client->send_reply(client->control_fd, 426, "Connection closed; transfer aborted.");
        return;
    }
}

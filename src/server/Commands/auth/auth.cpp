/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** auth
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Parser.hpp"
#include "Server.hpp"
extern "C" {
    #include "../../../../libs/myteams/logging_server.h"
}

void handle_LOGIN(Server &server, Connexion &client, std::vector<std::string>& args)
{
    std::string username = args[0];
    if (username.empty()) {
        client.send_reply(client.control_fd, 501, "Username is required.");
        return;
    }

    UserSession &user = server.get_or_create_user_by_name(username);
    if (user.logged_in) {
        client.send_reply(client.control_fd, 403, "User already logged in.");
        return;
    }
    client.session = user;
    client.logged_in = true;
    user.logged_in = true;

    server_event_user_logged_in(client.session.uuid_str.c_str());
    client.send_reply(client.control_fd, 200, "Login successful. Welcome, " + username + ". Your UUID is " + client.session.uuid_str);
}

void handle_LOGOUT(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (!client.logged_in) {
        client.send_reply(client.control_fd, 530, "User not logged in.");
        return;
    }

    if (UserSession *user = server->find_user_by_uuid(client->session.uuid_str); user)
        user->logged_in = false;

    server_event_user_logged_out(client.session.uuid_str.c_str());
    client.session.logged_in = false;
    client.logged_in = false;
    client.send_reply(client.control_fd, 200, "Logout successful. Goodbye, " + client.session.username + ".");
    server.remove_client(client.control_fd);
}
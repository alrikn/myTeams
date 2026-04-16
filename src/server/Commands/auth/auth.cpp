/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** auth
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Map.hpp"
#include "Parser.hpp"
#include "Server.hpp"
extern "C" {
    #include "../../../../libs/myteams/logging_server.h"
}

void handle_LOGIN(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (args.size() != 1) {
        client.send_reply(INVALID_ARGUMENTS, "Usage: /login <user_name>");
        return;
    }

    std::string username = args[0];
    if (username.empty()) {
        client.send_reply(INVALID_ARGUMENTS, "Username is required.");
        return;
    }

    UserSession &user = server.get_or_create_user_by_name(username);
    if (user.logged_in) {
        client.send_reply(FAILURE, "User already logged in.");
        return;
    }
    client.session = user;
    client.logged_in = true;
    user.logged_in = true;

    server_event_user_logged_in(client.session.uuid_str.c_str());
    client.send_reply(LOGIN_SUCCESS, client.session.uuid_str + "|" + client.session.username);
}

void handle_LOGOUT(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (!client.logged_in) {
        client.send_reply(NEEDS_LOGIN, "User not logged in.");
        return;
    }

    if (UserSession *user = server.find_user_by_uuid(client.session.uuid_str); user)
        user->logged_in = false;

    server_event_user_logged_out(client.session.uuid_str.c_str());
    //no need to send it directly to the client cus we are already sending it to everyone
    //client.send_reply(LOGOUT_SUCCESS, client.session.uuid_str + "|" + client.session.username);
    for (auto& pair : server._clients) {

        Connexion& other_client = pair.second;
        if (other_client.logged_in) {
            other_client.send_reply(LOGOUT_SUCCESS, client.session.uuid_str + "|" + client.session.username);
        }
    }
    client.session.logged_in = false;
    client.logged_in = false;
    server.remove_client(client.control_fd);
}

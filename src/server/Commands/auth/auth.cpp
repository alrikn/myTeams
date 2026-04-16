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
    client.session.logged_in = true;

    server_event_user_logged_in(client.session.uuid_str.c_str());
    client.send_reply(LOGIN_SUCCESS, client.session.uuid_str + "|" + client.session.username);
}

void handle_LOGOUT(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (!client.logged_in) {
        client.send_reply(NEEDS_LOGIN, "User not logged in.");
        return;
    }

    // mark user as logged out in the server's user registry
    if (UserSession *user = server.find_user_by_uuid(client.session.uuid_str); user) {
        user->logged_in = false;
    }

    server_event_user_logged_out(client.session.uuid_str.c_str());
    
    // send logout success to THIS client before disconnect
    client.send_reply(LOGOUT_SUCCESS, client.session.uuid_str + "|" + client.session.username);
    
    // Mark client as logged out locally (but keep socket alive)
    client.session.logged_in = false;
    client.logged_in = false;
    // NOTE: jia fait expres de NOT call remove_client() to keep socket in poll list for re login
}

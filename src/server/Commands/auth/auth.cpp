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
#include <memory>
#include <unordered_map>
extern "C" {
    #include "../../../../libs/myteams/logging_server.h"
}

void handle_LOGIN(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (args.size() != 1) {
        client.send_reply(INVALID_ARGUMENTS, "Usage: /login <user_name>");
        return;
    }
    if (client.logged_in) {
        client.send_reply(FAILURE, "Already logged in to an account. cannot log in twice in the same connexion");
        return;
    }

    std::string username = args[0];
    if (username.empty()) {
        client.send_reply(INVALID_ARGUMENTS, "Username is required.");
        return;
    }

    std::shared_ptr<UserSession> user = server.get_or_create_user_by_name(username);
    //we should be able to log in to the same user from 2 different connexions

    client.session = user;
    client.logged_in = true;
    user->logged_in = true;
    client.session->logged_in = true;

    server_event_user_logged_in(client.session->uuid_str.c_str());
    //std::unordered_map<int, Connexion> _clients = server._clients;
    //for (auto& pair : _clients) {
    //    Connexion& c = pair.second;
    //    if (c.logged_in) {
    //        c.send_reply(LOGIN_SUCCESS, client.session->uuid_str + "|" + client.session->username);
    //    }
    //}
    client.send_reply(LOGIN_SUCCESS, client.session->uuid_str + "|" + client.session->username);
}

void handle_LOGOUT(Server &server, Connexion &client, std::vector<std::string>& args)
{
    if (!client.logged_in) {
        client.send_reply(NEEDS_LOGIN, "User not logged in.");
        return;
    }

    // mark user as logged out in the server's user registry
    if (std::shared_ptr<UserSession> user = server.find_user_by_uuid(client.session->uuid_str); user)
        user->logged_in = false;


    server_event_user_logged_out(client.session->uuid_str.c_str());
    //no need to send it directly to the client cus we are already sending it to everyone
    //client.send_reply(LOGOUT_SUCCESS, client.session.uuid_str + "|" + client.session.username);
    //std::unordered_map<int, Connexion> _clients = server._clients; //make a copy of the clients map to avoid issues with erasing while iterating
    //for (auto& pair : _clients) {
    //    Connexion& c = pair.second;
    //    if (c.logged_in) {
    //        c.send_reply(LOGOUT_SUCCESS, client.session->uuid_str + "|" + client.session->username);
    //    }
    //}
    client.send_reply(LOGOUT_SUCCESS, client.session->uuid_str + "|" + client.session->username);


    client.session->logged_in = false;
    client.logged_in = false;
    server.remove_client(client.control_fd);
}

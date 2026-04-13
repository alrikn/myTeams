/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** ContextHandle
*/

#include "Command.hpp"
#include "ClientManager.hpp"
#include "Server.hpp"


void Command::handle_INFO()
{
    //based on the context, display details of the current resource
    //for now we will just display the user info, we will add team/channel/thread info later
    std::string info_message = "User info:\n";
    info_message += "Username: " + client->session.username + "\n";
    info_message += "UUID: " + client->session.uuid_str + "\n";
    
    client->send_reply(client->control_fd, 200, info_message);
}
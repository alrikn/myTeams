/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** privatemessage
*/

#include "Command.hpp"

#include "ClientManager.hpp"
#include "Parser.hpp"
#include "Server.hpp"
extern "C" {
    #include "../libs/myteams/logging_server.h"
}

//todo fix send so it takes a uuid to get a client instead of username
void handle_SEND(Server &server, Connexion &client, std::vector<std::string>& args)
{
    std::string receiver_uuid = args[0];
    std::string message_body = args[1]; //for now
    UserSession *receiver = server.find_user_by_uuid(receiver_uuid);
    if (!receiver) {
        client.send_reply(client.control_fd, 404, "User not found.");
        return;
    }
    PrivateMessage pm;
    //uuid_unparse(client->session.uuid, pm.sender_uuid.data());
    //uuid_unparse(receiver->uuid, pm.receiver_uuid.data());
    pm.body = message_body;
    pm.timestamp = std::time(nullptr);
    server._private_messages.push_back(pm);

    server_event_private_message_sended(pm.sender_uuid.data(), pm.receiver_uuid.data(), pm.body.c_str());
    client.send_reply(client.control_fd, 200, "Message sent to " + receiver_uuid + ".");

receiver_store:
    for (auto &pair : receiver->private_messages) {
        if (pair.first == pm.sender_uuid) {
            pair.second.push_back(pm);
            goto sender_store;
        }
    }
    //if can't find it then create a new entry for this sender
    receiver->private_messages[pm.sender_uuid] = std::vector<PrivateMessage>{pm};
sender_store:
    for (auto &pair : client.session.private_messages) {
        if (pair.first == pm.receiver_uuid) {
            pair.second.push_back(pm);
            continue;
        }
    }
    //if can't find it then create a new entry for this receiver
    client.session.private_messages[pm.receiver_uuid] = std::vector<PrivateMessage>{pm};

}

void handle_MESSAGES(Server &server, Connexion &client, std::vector<std::string>& args)
{
    UserSession &other_user = server.get_or_create_user_by_name(args[0]);
    std::string response = "Messages with " + args[0] + ":\n";
    std::string other_user_uuid;

    uuid_unparse(other_user.uuid, other_user_uuid.data());
    auto it = client.session.private_messages.find(other_user_uuid);
    if (it != client.session.private_messages.end()) {
        for (const auto &pm : it->second) {
            response += "[" + std::to_string(pm.timestamp) + "] " + pm.body + "\n";
        }
    } else {
        response += "No messages exchanged.";
    }
    client.send_reply(client.control_fd, 200, response);
}

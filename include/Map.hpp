/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** Map
*/

#ifndef INCLUDED_MAP_HPP
    #define INCLUDED_MAP_HPP

#include <iostream>
#include <unordered_map>
#include <string>


enum Cmd {
    HELP, //show help
    LOGIN, //set the user_name used by client
    LOGOUT, //disconnect the client from the server
    USERS, //get the list of all users that exist on the domain
    USER, // get details about the requested user
    SEND, //send a message to specific user
    MESSAGES, //list all messages exchanged with the specified user
    SUBSCRIBE, //subscribe to the events of a team and its sub directories (enable reception of all events from a team)
    SUBSCRIBED, //list all subscribed teams or list all users subscribed to a team
    UNSUBSCRIBE, //unsubscribe from a team
    USE, //Sets the command context to a team/channel/thread
    CREATE, //based on the context, create the sub resource
    LIST, //based on the context, list all the sub resources
    INFO, //based on the context, display details of the current resource
    UNKNOWN
};

//for finding the correct command
const std::unordered_map<std::string, Cmd> cmd_map = {
    {"/help", Cmd::HELP},
    {"/login", Cmd::LOGIN},
    {"/logout", Cmd::LOGOUT},
    {"/users", Cmd::USERS},
    {"/user", Cmd::USER},
    {"/send", Cmd::SEND},
    {"/messages", Cmd::MESSAGES},
    {"/subscribe", Cmd::SUBSCRIBE},
    {"/subscribed", Cmd::SUBSCRIBED},
    {"/unsubscribe", Cmd::UNSUBSCRIBE},
    {"/use", Cmd::USE},
    {"/create", Cmd::CREATE},
    {"/list", Cmd::LIST},
    {"/info", Cmd::INFO},
    //{Cmd::UNKNOWN, "UNKNOWN"}, if not in list we'll return unknown
};

const std::unordered_map<std::string, Cmd> str_to_cmd = {
    {"HELP", Cmd::HELP},
    {"LOGIN", Cmd::LOGIN},
    {"LOGOUT", Cmd::LOGOUT},
    {"USERS", Cmd::USERS},
    {"USER", Cmd::USER},
    {"SEND", Cmd::SEND},
    {"MESSAGES", Cmd::MESSAGES},
    {"SUBSCRIBE", Cmd::SUBSCRIBE},
    {"SUBSCRIBED", Cmd::SUBSCRIBED},
    {"UNSUBSCRIBE", Cmd::UNSUBSCRIBE},
    {"USE", Cmd::USE},
    {"CREATE", Cmd::CREATE},
    {"LIST", Cmd::LIST},
    {"INFO", Cmd::INFO},
};

const std::unordered_map<Cmd, std::string> cmd_to_str = {
    {Cmd::HELP, "HELP"},
    {Cmd::LOGIN, "LOGIN"},
    {Cmd::LOGOUT, "LOGOUT"},
    {Cmd::USERS, "USERS"},
    {Cmd::USER, "USER"},
    {Cmd::SEND, "SEND"},
    {Cmd::MESSAGES, "MESSAGES"},
    {Cmd::SUBSCRIBE, "SUBSCRIBE"},
    {Cmd::SUBSCRIBED, "SUBSCRIBED"},
    {Cmd::UNSUBSCRIBE, "UNSUBSCRIBE"},
    {Cmd::USE, "USE"},
    {Cmd::CREATE, "CREATE"},
    {Cmd::LIST, "LIST"},
    {Cmd::INFO, "INFO"},
};

/* I don't yet knwo what goes on with help
const std::unordered_map<std::string, std::string> help_map = {
    {"USER", "The USER command is for identifying the user\n"},
    {"PASS", "The PASS command is for setting the password\n"},
    {"CWD", "The CWD command to change directories\n"},
    {"CDUP", "The CDUP command is to change the directory to the parent directory\n"},
    {"QUIT", "The QUIT command is to quit the ftp client\n"},
    {"DELE", "The DELE command is to delete a file\n"},
    {"PWD", "The PWD command is to print the working directory\n"},
    {"PASV", "The PASV command open a server side port\n"},
    {"PORT", "The PORT command is to open a client side port\n"},
    {"HELP", "The HELP command displays this help message\n"},
    {"NOOP", "The NOOP command does nothing\n"},
    {"RETR", "The RETR command gets a file from the server\n"},
    {"STOR", "The STOR command puts a client side file on the server\n"},
    {"LIST", "The LIST command returns a list of files and directories\n"},
};
*/

//here we define hoew many arguments each command takes. (sometimes arguments are optional
//to define this )
static const std::unordered_map<Cmd, std::tuple<int, int>> args_map = {
    {Cmd::HELP, {0,0}},
    {Cmd::LOGIN, {1,1}},
    {Cmd::LOGOUT, {0,0}},
    {Cmd::USERS, {0,0}},
    {Cmd::USER, {1,1}},
    {Cmd::SEND, {2, 2}}, //at least 2 arguments,
    {Cmd::MESSAGES, {1,1}},
    {Cmd::SUBSCRIBE, {1,1}},
    {Cmd::SUBSCRIBED, {0,1}}, //0 or 1
    {Cmd::UNSUBSCRIBE, {1,1}},
    {Cmd::USE, {0,3}}, //0 to 3
    {Cmd::CREATE, {1,2}}, //at least 1, at most 2
    {Cmd::LIST, {0,1}}, //0 or 1
    {Cmd::INFO, {0,0}},

};

//checking if each command needs a login. (if true, then it needs login)
static const std::unordered_map<Cmd, bool> login_map = {

    {Cmd::HELP, false},
    {Cmd::LOGIN, false},
    {Cmd::LOGOUT, true},
    {Cmd::USERS, true},
    {Cmd::USER, true},
    {Cmd::SEND, true},
    {Cmd::MESSAGES, true},
    {Cmd::SUBSCRIBE, true},
    {Cmd::SUBSCRIBED, true},
    {Cmd::UNSUBSCRIBE, true},
    {Cmd::USE, true},
    {Cmd::CREATE, true},
    {Cmd::LIST, true},
    {Cmd::INFO, true},
    //{Cmd::UNKNOWN, "UNKNOWN"}, if not in list we'll return unknown
};

//we now need to ddecide how the server communicates with the cli

//here are the possible error values for the handlers
enum ERROR_VALUES {
    FAILURE = 400,
    NEEDS_LOGIN = 401,
    INVALID_COMMAND = 404,
    INVALID_ARGUMENTS = 405,
    ALREADY_EXIST = 409,
    UNKNOWN_USER = 410,
    UNKNOWN_TEAM = 411,
    UNKNOWN_CHANNEL = 412,
    UNKNOWN_THREAD = 413,
    UNKNOWN_MESSAGE = 414,
    COMMAND_NOT_IMPLEMENTED = 501,
};


enum SUCCESS_VALUES {
    DEFAULT_SUCCESS             = 200, // display whatever the server returns without a specific message
    //This is an event and every body should receive it
    LOGIN_SUCCESS               = 201, // display a message confirming the login and showing the user uuid
    //this is also an event and everybody should receive it
    LOGOUT_SUCCESS              = 202, // display a message confirming the logout
    USERS_DISPLAY               = 203, // display the list of users
    USER_DISPLAY                = 204, // display one user

    SEND_SUCCESS                = 205, // private message sent successfully
    MESSAGES_DISPLAY            = 206, // display private messages
    SUBSCRIBE_SUCCESS           = 207, // subscribe success
    SUBSCRIBED_TEAMS_DISPLAY    = 208, // display all teams that a user is subscribed to
    SUBSCRIBED_USERS_DISPLAY    = 209, // display all users subscribed to a team
    UNSUBSCRIBE_SUCCESS         = 210, // unsubscribe success

    USE_SUCCESS                 = 211, // context changed successfully

    TEAM_CREATED                = 212, // team created successfully
    CHANNEL_CREATED             = 213, // channel created successfully
    THREAD_CREATED              = 214, // thread created successfully
    REPLY_CREATED               = 215, // reply created successfully

    TEAMS_DISPLAY               = 216, // display teams
    CHANNELS_DISPLAY            = 217, // display channels
    THREADS_DISPLAY             = 218, // display threads
    REPLIES_DISPLAY             = 219, // display replies

    INFO_USER_DISPLAY           = 220, // display user info
    INFO_TEAM_DISPLAY           = 221, // display team info
    INFO_CHANNEL_DISPLAY        = 222, // display channel info
    INFO_THREAD_DISPLAY         = 223, // display thread info

    //only concerns other user
    EVENT_PRIV_MESSAGE_RECV     = 300, // event for private message reception
    //events are smth that every member of a team should receive
    EVENT_THREAD_REPLY_CREATED  = 301, // event for thread reply creation
    EVENT_TEAM_CREATED          = 302, // event for team creation
    EVENT_CHANNEL_CREATED       = 303, // event for channel creation
    EVENT_THREAD_CREATED        = 304, // event for thread creation
};

//now every value has a very specific meaning, and the cli calls the corresponding logging function based of the value returned by the handler.
//we need to make sure each handler returns the correct number of arguments

//-1 means there can be 1 or more, we don't care. anything else is a precise number
//be careful, this has nothing to do with the number of lines. each func should handle that by itself
static const std::unordered_map<int, int> code_args_map = {
    //success
    {DEFAULT_SUCCESS, -1},
    {LOGIN_SUCCESS, 2},
    {LOGOUT_SUCCESS, 2},
    {USERS_DISPLAY, 3},
    {USER_DISPLAY, 3},
    {SEND_SUCCESS, -1},
    {MESSAGES_DISPLAY, 3},
    {SUBSCRIBE_SUCCESS, 2},
    {SUBSCRIBED_TEAMS_DISPLAY, 3},
    {SUBSCRIBED_USERS_DISPLAY, 3},
    {UNSUBSCRIBE_SUCCESS, 2},
    {USE_SUCCESS, -1},
    {TEAM_CREATED, 3},
    {CHANNEL_CREATED, 3},
    {THREAD_CREATED, 5},
    {REPLY_CREATED, 4},
    {TEAMS_DISPLAY, 3},
    {CHANNELS_DISPLAY, 3},
    {THREADS_DISPLAY, 5},
    {REPLIES_DISPLAY, 4},
    {INFO_USER_DISPLAY, 3},
    {INFO_TEAM_DISPLAY, 3},
    {INFO_CHANNEL_DISPLAY, 3},
    {INFO_THREAD_DISPLAY, 5},
    {EVENT_PRIV_MESSAGE_RECV, 2},
    {EVENT_THREAD_REPLY_CREATED, 4},
    {EVENT_TEAM_CREATED, 3},
    {EVENT_CHANNEL_CREATED, 3},
    {EVENT_THREAD_CREATED, 5},
    //errors
    {FAILURE, -1},
    {UNKNOWN_USER, 1},
    {NEEDS_LOGIN, -1},
    {INVALID_COMMAND, -1},
    {INVALID_ARGUMENTS, -1},
    {ALREADY_EXIST, -1},
    {UNKNOWN_TEAM, 1},
    {UNKNOWN_CHANNEL, 1},
    {UNKNOWN_THREAD, 1},
    {UNKNOWN_MESSAGE, 1},
    {COMMAND_NOT_IMPLEMENTED, -1},
};

#endif

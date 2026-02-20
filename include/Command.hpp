/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Command
*/

#ifndef INCLUDED_COMMAND_HPP
    #define INCLUDED_COMMAND_HPP
    #include <string>


enum class Cmd {
    USER, PASS, CWD, CDUP, QUIT, DELE, PWD,
    PASV, PORT, HELP, NOOP, RETR, STOR, LIST, UNKNOWN
};

struct Command {
    Cmd cmd;
    std::string arg;//ingle string argument (rest of line), empty if none
};
#endif

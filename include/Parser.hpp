/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Parser
*/

#ifndef INCLUDED_PARSER_HPP
    #define INCLUDED_PARSER_HPP
    #include "Command.hpp"



Command parse_command(Command &command, const std::string& line);

#endif

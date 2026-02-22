/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** Parser
*/

#ifndef INCLUDED_PARSER_HPP
    #define INCLUDED_PARSER_HPP
    #include "Command.hpp"


class Parser
{
    private:
    protected:
    public:
        Parser();
        Parser(const Parser& other);
        Parser& operator=(const Parser& other);
        ~Parser() = default;

};

Command parse_command(const std::string& line);

#endif

/*
** EPITECH PROJECT, 2026
** personal_teams
** File description:
** this will be the main file for the cli client,
** it will be responsible for parsing the command line arguments and
** starting the client
*/

#include <cstdlib>
#include <iostream>

int main(int argc, char **argv)
{
    if (argc != 3) {
        std::cout << "USAGE: " << argv[0] << " ip port" << std::endl;
        return 84;
    }
    return 0;
}
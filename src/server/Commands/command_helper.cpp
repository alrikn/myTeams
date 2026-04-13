/*
** EPITECH PROJECT, 2026
** my_ftp
** File description:
** command_helper
*/

#include "ClientManager.hpp"
#include "Command.hpp"
#include "Server.hpp"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <netinet/in.h>
#include <dirent.h>
#include <unistd.h>

int Command::check_end_of_file(const char *buffer, const int buffer_size)
{
    for (int i = 0; i < buffer_size; i++) {
        if (buffer[i] == EOF) {
            return i;
        }
    }
    return buffer_size;
}

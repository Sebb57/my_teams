/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** utils.hpp
*/

#ifndef UTILS_HPP_
    #define UTILS_HPP_

#include <string>
#include <cctype>
#include "macros.h"

inline bool isValidUuid(const std::string &s)
{
    if (s.size() != UUID_LENGTH)
        return false;
    for (int i = 0; i < 36; i++) {
        if (i == 8 || i == 13 || i == 18 || i == 23) {
            if (s[i] != '-')
                return false;
        } else {
            if (!isxdigit(s[i]))
                return false;
        }
    }
    return true;
}
int set_nonblocking(int fd);

#endif /* UTILS_HPP_ */




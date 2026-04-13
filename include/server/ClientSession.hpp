/*
** EPITECH PROJECT, 2026
** my_teams
** File description:
** ClientSession.hpp
*/

#ifndef CLIENTSESSION_HPP_
    #define CLIENTSESSION_HPP_

#include <string>
#include <exception>

namespace TeamsServer {
struct ClientSession {
    int fd;
    bool isAuthenticated = false;
    bool isAdmin = false;
    std::string userUuid = "";
    std::string userName = "";

    std::string teamUuid = "";
    std::string channelUuid = "";
    std::string threadUuid = "";
    std::string input;

    void send(const std::string &message);

    class SendFail : public std::exception {
        public:
            SendFail() = default;
            virtual const char* what() const noexcept override
            {
                return "Unable to send the message to user.";
            }
    };
};
}

#endif /* CLIENTSESSION_HPP_ */

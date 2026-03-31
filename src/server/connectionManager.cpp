#include "ConnectionManager.hpp"
#include "ClientSession.hpp"
#include "Server.hpp"
#include <exception>
#include <sys/epoll.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>

int set_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);

    if (flags == -1)
        return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

TeamsServer::ConnectionManager::ConnectionManager(int sfd) : _sfd(sfd)
{
    this->_epfd = epoll_create1(EPOLL_CLOEXEC);
    this->_ev.events = EPOLLIN;
    this->_ev.data.fd = this->_sfd;
    
    if (this->_epfd == -1)
        throw TeamsServer::ConnectionManager::ConnectionManagerFailed();
    if (epoll_ctl(this->_epfd, EPOLL_CTL_ADD, this->_sfd, &this->_ev) == -1)
        throw TeamsServer::ConnectionManager::ConnectionManagerFailed();
}

std::vector<TeamsServer::ClientSession> TeamsServer::ConnectionManager::listen()
{
    std::vector<ClientSession> data{};
    static int nfds = epoll_wait(this->_epfd, this->_events, MAX_EVENTS, -1);

    if (nfds == -1)
        throw std::exception(); // epoll_wait fail exception custom a faire
    for (int i = 0; i < nfds; i++) {
        ClientSession newClient;
        uint32_t e = this->_events[i].events;
        int fd = this->_events[i].data.fd;
        if (e & (EPOLLERR | EPOLLHUP | EPOLLRDHUP)) {
            close(fd);
            continue;
        }
        if (fd == this->_sfd) {
            for (;;) {
                int client_fd = accept(this->_sfd, NULL, NULL);
                if (client_fd == -1)
                    throw std::exception(); // accept fail exception custom a faire
                if (set_nonblocking(client_fd) == -1) {
                    close(client_fd);
                    continue;
                }
                struct epoll_event cev;
                cev.events = EPOLLIN | EPOLLRDHUP;
                cev.data.fd = client_fd;
                if (epoll_ctl(this->_epfd, EPOLL_CTL_ADD, client_fd, &cev) == -1) {
                    close(client_fd);
                    continue;
                }
                newClient.fd = fd;
                newClient.isAuthenticated = false;
                newClient.isAdmin = false;
                newClient.userUuid = "1";
            }
        } else if (e & EPOLLIN) {
            char buf[4096];

            for (;;) {
                ssize_t r = read(fd, buf, sizeof(buf));
                if (r > 0) {
                    this->fdToClientMap[fd].input = buf;
                    newClient.input = buf;
                } else if (r == 0) {
                    close(fd);
                    break;
                } else {
                    if (errno == EAGAIN || errno == EWOULDBLOCK)
                        break;
                    close(fd);
                    break;
                }
            }
        }
        data.push_back(newClient);
    }
    return data;
}

void TeamsServer::ConnectionManager::update(std::vector<ClientSession>&)
{
}

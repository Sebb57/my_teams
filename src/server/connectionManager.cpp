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
    std::vector<ClientSession> data;

    int nfds = epoll_wait(this->_epfd, this->_events, MAX_EVENTS, -1);
    if (nfds == -1)
        throw std::exception();
    for (int i = 0; i < nfds; i++) {
        uint32_t e = this->_events[i].events;
        int fd = this->_events[i].data.fd;
        if (e & (EPOLLERR | EPOLLHUP | EPOLLRDHUP)) {
            close(fd);
            this->fdToClientMap.erase(fd);
            continue;
        }
        if (fd == this->_sfd) {
            for (;;) {
                int client_fd = accept(this->_sfd, NULL, NULL);
                if (client_fd == -1) {
                    if (errno == EAGAIN || errno == EWOULDBLOCK)
                        break;
                    throw std::exception();
                }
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
                ClientSession session;
                session.fd = client_fd;
                session.isAuthenticated = false;
                session.isAdmin = false;
                session.userUuid = "1";
                this->fdToClientMap[client_fd] = session;
            }
        } else if (e & EPOLLIN) {
            char buf[4096];
            ClientSession &session = this->fdToClientMap[fd];
            session.fd = fd;

            for (;;) {
                ssize_t r = read(fd, buf, sizeof(buf));
                if (r > 0) {
                    session.input.clear();
                    session.input.append(buf, r);
                } else if (r == 0) {
                    close(fd);
                    this->fdToClientMap.erase(fd);
                    break;
                } else {
                    if (errno == EAGAIN || errno == EWOULDBLOCK)
                        break;
                    close(fd);
                    this->fdToClientMap.erase(fd);
                    break;
                }
            }
            if (!session.input.empty())
                data.push_back(session);
        }
    }
    return data;
}

void TeamsServer::ConnectionManager::update(std::vector<ClientSession>&)
{
}

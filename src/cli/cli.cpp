#include "Cli.hpp"
#include <cerrno>
#include <cctype>
#include <cstring>
#include <iostream>
#include <sstream>

static std::string trim(const std::string& str, const std::string& whitespace = " \t\r\n")
{
    const auto strBegin = str.find_first_not_of(whitespace);
    if (strBegin == std::string::npos)
        return "";
    const auto strEnd = str.find_last_not_of(whitespace);
    const auto strRange = strEnd - strBegin + 1;
    return str.substr(strBegin, strRange);
}

static std::string formatArgsWithPipe(const std::string& input)
{
    std::vector<std::string> tokens;
    std::string current;
    std::string result;
    bool inQuotes = false;
    bool escaped = false;

    for (unsigned char c : input) {
        if (escaped) {
            current += static_cast<char>(c);
            escaped = false;
            continue;
        }
        if (c == '\\' && inQuotes) {
            escaped = true;
            continue;
        }
        if (c == '"') {
            inQuotes = !inQuotes;
            continue;
        }
        if (std::isspace(c) && !inQuotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            continue;
        }
        current += static_cast<char>(c);
    }
    if (!current.empty())
        tokens.push_back(current);
    for (const auto &token : tokens) {
        if (!result.empty())
            result += "|";
        result += token;
    }
    return result;
}

static std::vector<std::string> splitByPipe(const std::string &line)
{
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string part;

    while (std::getline(ss, part, '|'))
        parts.push_back(part);
    return parts;
}

namespace TeamsCli {
Cli *Cli::currentInstance = nullptr;
}

TeamsCli::Cli::Cli(const std::string &ip, int port) : _ip(ip), _port(port)
{
    currentInstance = this;
    using_history();
    read_history(_historyFile.c_str());
    rl_attempted_completion_function = &Cli::completionCallback;
    connectToServer();
}

TeamsCli::Cli::~Cli()
{
    write_history(_historyFile.c_str());
    if (this->_sock != -1)
        close(this->_sock);
}

char **TeamsCli::Cli::completionCallback(const char *text, int start, int end)
{
    (void)end;
    if (start == 0)
        return rl_completion_matches(text, &Cli::commandGenerator);
    return nullptr;
}

char *TeamsCli::Cli::commandGenerator(const char *text, int state)
{
    static std::vector<std::string> matches;
    static std::size_t index = 0;

    if (state == 0) {
        matches.clear();
        index = 0;
        std::string prefix(text);
        for (const auto &[name, _] : currentInstance->_commands) {
            if (name.rfind(prefix, 0) == 0)
                matches.push_back(name);
        }
    }
    if (index < matches.size())
        return strdup(matches[index++].c_str());
    return nullptr;
}

void TeamsCli::Cli::lineCallback(char *line)
{
    if (!currentInstance)
        return;
    if (!line) {
        currentInstance->_running = false;
        return;
    }
    std::string input = trim(line);
    if (!input.empty())
        add_history(line);
    free(line);
    currentInstance->handleLine(input);
}

void TeamsCli::Cli::connectToServer()
{
    struct addrinfo hints{};
    struct addrinfo *result = nullptr;
    struct addrinfo *rp = nullptr;
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    const std::string portStr = std::to_string(this->_port);
    int ret = getaddrinfo(_ip.c_str(), portStr.c_str(), &hints, &result);
    if (ret != 0)
        throw CliCreationFailed("getaddrinfo failed");
    for (rp = result; rp != nullptr; rp = rp->ai_next) {
        this->_sock = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (this->_sock == -1)
            continue;
        if (connect(this->_sock, rp->ai_addr, rp->ai_addrlen) == 0)
            break;
        close(this->_sock);
        this->_sock = -1;
    }
    freeaddrinfo(result);
    if (this->_sock == -1)
        throw CliCreationFailed("Unable to connect to server");
}

void TeamsCli::Cli::sendLine(const std::string &line)
{
    std::string msg = trim(line);
    std::size_t total = 0;

    if (msg.empty())
        return;
    this->_lastCommand = msg.substr(0, msg.find('|'));
    msg += "\r\n";
    while (total < msg.size()) {
        ssize_t sent = send(this->_sock, msg.data() + total, msg.size() - total, 0);
        if (sent < 0) {
            if (errno == EINTR)
                continue;
            throw CliCreationFailed("send failed");
        }
        if (sent == 0)
            throw CliCreationFailed("send failed");
        total += static_cast<std::size_t>(sent);
    }
}

void TeamsCli::Cli::printServerLine(const std::string &line)
{
    rl_on_new_line();
    std::cout << "\r" << line << std::endl;
    rl_on_new_line();
    rl_redisplay();
}

std::string TeamsCli::Cli::getLoggingCommandKey(const std::vector<std::string> &parts) const
{
    if (parts.empty())
        return "";
    if (parts[0] == "EVT" && parts.size() >= 2)
        return parts[0] + "|" + parts[1];
    if (parts.size() < 2)
        return "";
    if (parts[0] == "200") {
        if (parts[1] == "USER" &&
            (this->_lastCommand == "users" || this->_lastCommand == "subscribed"))
            return "USER_LIST";
        if (parts[1] == "TEAM" &&
            (this->_lastCommand == "list" || this->_lastCommand == "subscribed"))
            return "TEAM_LIST";
        if (parts[1] == "CHANNEL" && this->_lastCommand == "list")
            return "CHANNEL_LIST";
        if (parts[1] == "THREAD" && this->_lastCommand == "list")
            return "THREAD_LIST";
        if (parts[1] == "REPLY")
            return "REPLY_LIST";
        return parts[1];
    }
    if ((parts[0] == "401" || parts[0] == "404" || parts[0] == "409") &&
        parts.size() >= 2)
        return parts[1];
    return "";
}

bool TeamsCli::Cli::shouldIgnoreServerLine(const std::vector<std::string> &parts) const
{
    return parts.size() >= 2 && parts[0] == "200" &&
        (parts[1] == "OK" || parts[1] == "END");
}

void TeamsCli::Cli::parseServerLine(const std::string &line)
{
    std::vector<std::string> parts = splitByPipe(line);

    if (parts.empty())
        return;
    if (shouldIgnoreServerLine(parts))
        return;
    const std::string key = getLoggingCommandKey(parts);
    auto it = _loggingsCommands.find(key);
    if (it != _loggingsCommands.end()) {
        it->second(parts);
        printServerLine("");
        return;
    }
    printServerLine("[server] " + line);
}

void TeamsCli::Cli::receiveFromServer()
{
    char buffer[4096];
    ssize_t n = recv(this->_sock, buffer, sizeof(buffer), 0);

    if (n == 0) {
        printServerLine("Server closed the connection.");
        this->_running = false;
        return;
    }
    if (n < 0) {
        if (errno == EINTR)
            return;
        throw CliCreationFailed("recv failed");
    }
    this->_recvBuffer.append(buffer, static_cast<std::size_t>(n));
    std::size_t pos = 0;
    while ((pos = this->_recvBuffer.find('\n')) != std::string::npos) {
        std::string line = this->_recvBuffer.substr(0, pos);
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        this->_recvBuffer.erase(0, pos + 1);
        parseServerLine(line);
    }
}

void TeamsCli::Cli::handleLine(const std::string &line)
{
    if (line.empty())
        return;
    std::size_t space = line.find(' ');
    std::string name = (space == std::string::npos) ? line : line.substr(0, space);
    std::string rawArgs = (space == std::string::npos) ? "" : trim(line.substr(space + 1));
    std::string args = formatArgsWithPipe(rawArgs);
    auto it = _commands.find(name);
    if (it != _commands.end())
        it->second(args);
    else
        std::cout << "Unknown command: " << line << std::endl;
}

void TeamsCli::Cli::run()
{
    rl_callback_handler_install(_prompt.c_str(), &Cli::lineCallback);
    struct pollfd fds[2];
    fds[0].fd = STDIN_FILENO;
    fds[0].events = POLLIN;
    fds[1].fd = this->_sock;
    fds[1].events = POLLIN;

    while (this->_running) {
        int ret = poll(fds, 2, -1);
        if (ret < 0) {
            if (errno == EINTR)
                continue;
            rl_callback_handler_remove();
            throw CliCreationFailed("poll failed");
        }
        if (fds[0].revents & POLLIN)
            rl_callback_read_char();
        if (fds[1].revents & POLLIN)
            receiveFromServer();
        if (fds[1].revents & (POLLHUP | POLLERR | POLLNVAL)) {
            printServerLine("Disconnected from server.");
            this->_running = false;
        }
    }
    rl_callback_handler_remove();
}

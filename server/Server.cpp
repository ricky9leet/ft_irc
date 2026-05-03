#include "Server.hpp"
#include "../join/join.hpp"

Server::Server(string port, string password)
{
    char *end;
    errno = 0;
    long val = std::strtol(port.c_str(), &end, 10);
    if (errno == ERANGE || (val > INT_MAX || val < INT_MIN) || (val < 1024 || val > 65535))
        throw runtime_error("port isn't a valid value");
    this->port = static_cast<int>(val);
    this->password = password;
    std::cout << "Server started at: " << port
              << ", and the password: " << std::string(this->password.length(), '*')
              << std::endl;
}

Server::~Server()
{
    std::cout << "\nServer is shutting down..." << std::endl;
    for (std::map<int, Client>::iterator it = clients.begin(); it != clients.end(); it++)
    {
        if (it->second.getFd() > 0)
            close(it->second.getFd());
    }
    if (listen_fd > 0)
        close(listen_fd);
}

void signal_handler(int sig)
{
}

void Server::init()
{
    signal(SIGINT, signal_handler);
    signal(SIGQUIT, SIG_IGN);

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd < 0)
        throw runtime_error("socket: unable to create socket");
    if (fcntl(listen_fd, F_SETFL, O_NONBLOCK) < 0)
        throw runtime_error("fcntl: can't set non blocking mode");
    int opt = 1;
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
        throw runtime_error("setsockopt: unable to set socket options");

    sockaddr_in addr;

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_fd, (sockaddr *)&addr, sizeof(addr)) < 0)
        throw runtime_error("bind: unable to bind socket");
    if (listen(listen_fd, 128) < 0)
        throw runtime_error("listen: unable to listen");

    pollfd serverpoll = {};
    serverpoll.fd = listen_fd;
    serverpoll.events = POLLIN;
    poll_fds.push_back(serverpoll);
}

void Server::run()
{
    while (1337)
    {
        errno = 0;
        if (poll(poll_fds.data(), poll_fds.size(), -1) < 0)
        {
            if (errno == EINTR)
                throw runtime_error("CTRL+C recieved");
            throw runtime_error("poll: can't recieve data");
        }
        size_t size = poll_fds.size();
        for (size_t i = 0; i < size; i++)
        {
            if (poll_fds[i].fd == listen_fd && (poll_fds[i].revents & POLLIN))
                acceptClient(poll_fds);
            else if (poll_fds[i].revents & POLLIN)
                handleClient(poll_fds[i].fd);
        }
    }
}

void Server::acceptClient(vector<pollfd> &fds)
{
    sockaddr_in client_addr;
    socklen_t sock_len = sizeof(client_addr);

    int client_fd = accept(listen_fd, (sockaddr *)&client_addr, &sock_len);

    if (client_fd < 0)
        throw runtime_error("accept: can't accept sock");

    if (fcntl(client_fd, F_SETFL, O_NONBLOCK) < 0)
        throw runtime_error("fcntl: can't set non blocking mode");
    clients[client_fd] = Client(client_fd);

    pollfd p = {};
    p.fd = client_fd;
    p.events = POLLIN;
    fds.push_back(p);
}

void Server::handleClient(int fd)
{
    char buffer[512];
    int bytes = recv(fd, buffer, sizeof(buffer), 0);

    if (bytes <= 0)
        return removeClient(fd);

    std::string &buf = clients[fd].getBuff();

    buf.append(buffer, bytes);

    size_t pos;
    while ((pos = buf.find("\r\n")) != std::string::npos)
    {
        std::string raw = buf.substr(0, pos);
        buf.erase(0, pos + 2);
        try { parseCommand(fd, raw); }
        catch (std::exception &e) { break; }
    }
}

void Server::removeClient(int fd)
{
    close(fd);
    clients.erase(fd);
    for (size_t i = 0; i < poll_fds.size(); i++)
    {
        if (poll_fds[i].fd == fd)
        {
            poll_fds.erase(poll_fds.begin() + i);
            break;
        }
    }
}

void Server::parseCommand(int fd, const std::string &line)
{
    std::istringstream iss(line);

    std::vector<std::string> cmd;
    std::string word;

    while (iss >> word)
    {
        if (word[0] == ':')
        {
            // std::string trailing = word.substr(1);
            std::string rest;
            std::getline(iss, rest);
            word += rest;
            cmd.push_back(word);
            break;
        }
        cmd.push_back(word);
    }
    cout << "====================" << endl;
    std::cout << "CMD: " << cmd[0] << std::endl;
    for (size_t i = 1; i < cmd.size(); i++)
        std::cout << "param[" << i << "]: " << cmd[i] << std::endl;
    executeCommand(fd, cmd, line);
}

void Server::sendToClient(int fd, string msg)
{
    msg += "\r\n";
    if (send(fd, msg.c_str(), msg.size(), 0) <= -1)
        throw runtime_error("send: can't send msg to client");
}

void Server::executeCommand(int fd, vector<string> &cmd, string line)
{
    if (cmd.empty())
        return;

    if (cmd[0] == "PASS")
        handlePASS(fd, cmd);
    else if (cmd[0] == "NICK")
        handleNICK(fd, cmd);
    else if (cmd[0] == "USER")
        handleUSER(fd, cmd);
    else if (cmd[0] == "PING")
        handlePING(fd, cmd);
    else if (cmd[0] == "QUIT")
        handleQUIT(fd, cmd);
    else
    {
        if (cmd[0] == "WHOIS")
            handleWHOIS(fd, cmd);
        else if (cmd[0] == "PRIVMSG")
            handleprvmsg(fd, cmd);
        else if (cmd[0] == "JOIN")
        {
            joinCommand(clients[fd], cmd);
        }
        else if (cmd[0] == "MODE") handleMode(fd, cmd);
        else if (cmd[0] == "TOPIC") handleTopic(fd, cmd);
		else if (cmd[0] == "INVITE") inviteCommand(clients[fd], cmd);
		else if (cmd[0] == "KICK") kickCommand(clients[fd], cmd);
    }    
}

Client *Server::getClientByNick(const std::string &nick)
{
    for (std::map<int, Client>::iterator it = clients.begin(); it != clients.end(); it++)
    {
        if (it->second.getNickname() == nick)
        {
            Client *dest = &it->second;
            return (dest);
        }
    }
    return (NULL);
}

string Server::getPrefix(int fd) const
{
    if (!clients.count(fd))
        return ("");
    return (clients.at(fd).getPrefix());
}

// what are containers
// why do we have different containers
// what are the types of containers
// what is STL
// what are templates
// iterators
// algorithms
// relationship between them
// 3lach daro
// LI'HWAK
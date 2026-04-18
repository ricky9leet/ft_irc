#include "Server.hpp"
#include "../JOIN/join.hpp"
Server::Server(string port, string password)
{
    char *end;
    errno = 0;
    long val = std::strtol(port.c_str(), &end, 10);
    if (errno == ERANGE || (val > INT_MAX || val < INT_MIN)
        || (val < 1024 || val > 65535))
        throw runtime_error("port isn't a valid value");
    this->port = static_cast<int>(val);
    this->password = password;
    std::cout << "Server started at: " << port
              << ", and the password: " << std::string(this->password.length(), '*')
              << std::endl;
}

Server::~Server()
{
    std::cout << "Server is shutting down..." << std::endl;
}

void Server::init()
{
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd < 0)
        throw runtime_error("socket: unable to create socket");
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
        int a;
        if ((a = poll(poll_fds.data(), poll_fds.size(), -1)) < 0)
        {
            cout << errno << endl;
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

    clients[client_fd] = Client(client_fd);

    std::string msg = ":irc 001 rick :Welcome to 1 IRC\r\n";
    send(client_fd, msg.c_str(), msg.size(), 0);


    pollfd p = {};
    p.fd = client_fd;
    p.events = POLLIN;
    fds.push_back(p);

    cout << "New Client : " << client_fd << endl;
}

void Server::handleClient(int fd)
{
    char buffer[1024];
    int bytes = recv(fd, buffer, sizeof(buffer), 0);

    if (bytes <= 0)
    {
        removeClient(fd);
        return;
    }

    std::string &buf = clients[fd].getBuff();
    
    buf.append(buffer, bytes);

    size_t pos;
    while ((pos = buf.find("\r\n")) != std::string::npos)
    {
        std::string raw = buf.substr(0, pos);
        buf.erase(0, pos + 2);
        parseCommand(fd, raw);
    }

    // std::cout << "Client " << fd << ": " << clients[fd].getBuff() << std::endl;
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

void Server::parseCommand(int fd, const std::string& line)
{
    cout << line << endl;
    std::istringstream iss(line);

    std::string command;
    iss >> command;

    std::vector<std::string> params;
    std::string word;

    while (iss >> word)
    {
        if (word[0] == ':')
        {
            std::string trailing = word.substr(1);
            std::string rest;
            std::getline(iss, rest);
            trailing += rest;
            params.push_back(trailing);
            break;
        }
        params.push_back(word);
    }
    std::cout << "CMD: " << command << std::endl;
    for (size_t i = 0; i < params.size(); i++)
        std::cout << "param[" << i << "]: " << params[i] << std::endl;
    // executeCommand(fd, command, params);
}

Client *Server::getClientByNick(const std::string &nick)
{
    for(std::map<int, Client>::iterator it = clients.begin(); it != clients.end(); it++)
    {
        if (it->second.getNickname() == nick)
        {
            Client *dest = &it->second;
            return (dest);
        }
    }
    return (NULL);
}
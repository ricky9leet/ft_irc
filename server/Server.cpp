#include "Server.hpp"

Server::Server(int port, string password)
{
    std::cout << "Server started at: " << port << std::endl;
    this->port = port;
    this->password = password;
}

Server::~Server()
{
    std::cout << "Server is shutting down..." << std::endl;
}

void    Server::run()
{

}

void	Server::init()
{
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd < -1)
        throw runtime_error("socket: unable to create socket");
    int opt = 1;
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < -1)
        throw runtime_error("setsockopt: unable to set socket options");

    sockaddr_in addr;

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_fd, (sockaddr*)&addr, sizeof(addr)) < 0)
        throw runtime_error("bind: unable to bind socket");
    if (listen(listen_fd, 128) < 0)
        throw runtime_error("listen: unable to listen");
    while (true);
    cout << "Listening on port :" << port << endl;
}

void	Server::acceptClient(int fd)
{

}

void	Server::removeClient(int fd)
{

}

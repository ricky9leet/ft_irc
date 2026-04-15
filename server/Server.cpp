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
    cout << "Listening on port :" << port << endl;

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

    pollfd p = {};
    p.fd = client_fd;
    p.events = POLLIN;
    fds.push_back(p);

    cout << "New Client : " << client_fd << endl;
}

void Server::handleClient(int fd)
{
    char buffer[1024];
    int bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);

    if (bytes <= 0)
    {
        cout << "recv: " << bytes << endl;
        removeClient(fd);
        return;
    }
    buffer[bytes] = 0;

    clients[fd].getBuff().append(buffer, bytes);

    std::cout << "Client " << fd << ": " << clients[fd].getBuff() << std::endl;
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

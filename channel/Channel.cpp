#include "Channel.hpp"
#include "Client.hpp"

Channel::Channel(const std::string& name) : _name(name) {}

const std::string& Channel::getName() const
{
    return _name;
}

void Channel::addClient(Client* client)
{
    int fd = client->getFd();
    _clients[fd] = client;
}

void Channel::removeClient(int fd)
{
    _clients.erase(fd);
}

bool Channel::hasClient(int fd) const
{
    return _clients.find(fd) != _clients.end();
}

void Channel::addOperator(Client* client)
{
    int fd = client->getFd();
    _operators[fd] = client;
}

bool Channel::isOperator(int fd) const
{
    return _operators.find(fd) != _operators.end();
}


#include "Channel.hpp"
#include "../server/Client.hpp"

Channel::Channel(const std::string& name) : _name(name), topicRestricted(false) {}

const std::string& Channel::getName() const
{
    return _name;
}

void Channel::addClient(Client& client)
{
    int fd = client.getFd();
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

void Channel::addOperator(Client& client)
{
    int fd = client.getFd();
    _operators[fd] = client;
}

bool Channel::isOperator(int fd) const
{
    return _operators.find(fd) != _operators.end();
}

void Channel::broadcast(const std::string& message, int senderFd)
{
    std::map<int, Client>::iterator it = _clients.begin();

    while (it != _clients.end())
    {
        int fd = it->first;

        if (fd != senderFd)
            send(fd, message.c_str(), message.size(), 0);

        ++it;
    }
}

std::string Channel::getTopic() const
{
    return (topic);
}

bool Channel::isTopicRestricted() const
{
    return(topicRestricted);
}

void Channel::setTopic(std::string &tpc)
{
    topic = tpc;
}

void Channel::addInvitedClient(Client* client)
{
    int fd = client->getFd();
    _invitedClients[fd] = client;
}

bool Channel::isInvited(int fd) const
{
    return _invitedClients.find(fd) != _invitedClients.end();
}

void Channel::removeInvitedClient(int fd)
{
    _invitedClients.erase(fd);
}
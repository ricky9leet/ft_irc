#include "Channel.hpp"
#include "../server/Client.hpp"
#include "../server/Server.hpp"

Channel::Channel(const std::string& name) : _name(name), topicRestricted(false),
isInviteOnly(false), userLimit(0) {}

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
	setmembers(0);
}

void Channel::removeOperator(int fd)
{
    _operators.erase(fd);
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
            Server::sendToClient(fd, message);

        cout << "Sent to : " << it->second.getNickname() << endl;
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

std::string Channel::getModesString() const
{
    std::string m = "+";
    std::string secondString;

    if (isInviteOnly)
        m += "i";
    if (topicRestricted)
        m += "t";
    if (!key.empty())
    {
        m += "k";
        secondString = " " + key;
    }
    if (userLimit > 0)
    {
        m += "l";
        std::ostringstream ss;
        ss << " " << userLimit;
        secondString += ss.str();
    }
    return (m + secondString);
}

void Channel::setInviteOnly(bool sign)
{
    isInviteOnly = sign;
}

void Channel::setTopicRestriction(bool sign)
{
    topicRestricted = sign;
}

void Channel::setKey(const std::string &pass)
{
    key = pass;
}

void Channel::setLimit(int l)
{
    userLimit = l;
}

bool Channel::getisInviteOnly() const
{
    return isInviteOnly;
}

bool Channel::hasKey() const
{
    return !key.empty();
}

const std::string& Channel::getKey() const
{
    return key;
}


void Channel::setmembers(int check)
{
    if(check == 1)
        members++;
    if(check == 0)
        members--;
}

int Channel::getmembers() const
{
    return members;
}

int Channel::getuserlitmit() const
{
    return userLimit;
}
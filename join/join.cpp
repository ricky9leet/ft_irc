#include "join.hpp"

std::vector<std::string> split(const std::string& str, char delimiter)
{
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string item;

    while (std::getline(ss, item, delimiter))
        result.push_back(item);

    return result;
}

void Server::joinSingleChannel(Client& client,
                               const std::string& channelName,
                               const std::string& key)
{
    if (channelName.empty() || channelName[0] != '#')
    {
        std::string error = "403 " + channelName + " :No such channel\r\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    std::map<std::string, Channel>::iterator it = _channels.find(channelName);

    if (it == _channels.end())
    {
        _channels.insert(std::make_pair(channelName, Channel(channelName)));
        it = _channels.find(channelName);

        Channel& newChannel = it->second;

        newChannel.addClient(&client);
        newChannel.addOperator(&client);

        std::string joinmsg = ":" + client.getNickname() +
                              "!~" + client.getUsername() +
                              "@localhost JOIN :" +
                              channelName + "\r\n";

        send(client.getFd(), joinmsg.c_str(), joinmsg.size(), 0);
        return;
    }

    Channel& channel = it->second;

    if (channel.getisInviteOnly() && !channel.isInvited(client.getFd()))
    {
        std::string err = "473 " + channelName + " :Cannot join channel (+i)\r\n";
        send(client.getFd(), err.c_str(), err.size(), 0);
        return;
    }

    if (channel.hasKey() && channel.getKey() != key)
    {
        std::string err = "475 " + channelName + " :Cannot join channel (+k)\r\n";
        send(client.getFd(), err.c_str(), err.size(), 0);
        return;
    }

    if (channel.hasClient(client.getFd()))
        return;

    channel.addClient(&client);

    if (channel.isInvited(client.getFd()))
        channel.removeInvitedClient(client.getFd());

    std::string joinmsg = ":" + client.getNickname() +
                          "!~" + client.getUsername() +
                          "@localhost JOIN :" +
                          channelName + "\r\n";

    channel.broadcast(joinmsg, client.getFd());
    send(client.getFd(), joinmsg.c_str(), joinmsg.size(), 0);
}
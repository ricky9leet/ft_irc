#include "join.hpp"

void Server::joinCommand(Client& client, const std::vector<std::string>& tokens)
{
    if (tokens.size() < 2)
    {
        send(client.getFd(), "461 JOIN :Not enough parameters\r\n", 37, 0);
        return;
    }

    std::string channelName = tokens[1];

    if (channelName.empty() || channelName[0] != '#')
    {
        std::string error = "403 " + channelName + " :No such channel\r\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    if (_channels.find(channelName) == _channels.end())
    {
        _channels[channelName] = Channel(channelName);

        _channels[channelName].addOperator(&client);
    }

    Channel& channel = _channels[channelName];

    // if (channel.hasClient(client.getFd()))
    //     return;

    channel.addClient(&client);

    std::string joinmsg = ":" + client.getNickname() +
                          "!~" + client.getUsername() +
                          "@localhost JOIN :" +
                          channelName + "\r\n";

    channel.broadcast(joinmsg, client.getFd());

    send(client.getFd(), joinmsg.c_str(), joinmsg.size(), 0);
}
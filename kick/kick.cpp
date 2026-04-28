#include "kick.hpp"

void Server::kickCommand(Client& client, const std::vector<std::string>& tokens)
{
    if (tokens.size() < 3)
    {
        send(client.getFd(), "461 KICK :Not enough parameters\r\n", 37, 0);
        return;
    }

    std::string channelName = tokens[1];
    std::string nickname = tokens[2];

    std::map<std::string, Channel>::iterator chanIt = _channels.find(channelName);
    if (chanIt == _channels.end())
    {
        std::string error = "403 " + channelName + " :No such channel\r\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    Channel& channel = chanIt->second;

    if (!channel.hasClient(client.getFd()))
    {
        std::string error = ":ft_irc 442 " + client.getNickname() + " " + channelName + " :You're not on that channel";
		sendToClient(client.getFd(), error);
        return;
    }

    if (!channel.isOperator(client.getFd()))
    {
        std::string error = "482 " + channelName + " :You're not channel operator\r\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    Client* target = NULL;
    std::map<int, Client>::iterator it = clients.begin();

    while (it != clients.end())
    {
        if (it->second.getNickname() == nickname)
        {
            target = &it->second;
            break;
        }
        ++it;
    }

    if (target == NULL)
    {
        std::string error = "401 " + nickname + " :No such nick\r\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    if (!channel.hasClient(target->getFd()))
    {
        std::string error = "441 " + nickname + " " + channelName + " :They aren't on that channel\r\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    std::string kickMsg = ":" + client.getNickname() +
                          "!~" +
                          "@localhost KICK " +
                          channelName + " " +
                          target->getNickname() +
                          " :Kicked from channel\r\n";

    channel.broadcast(kickMsg, -1);

    send(target->getFd(), kickMsg.c_str(), kickMsg.size(), 0);

    channel.removeClient(target->getFd());
}
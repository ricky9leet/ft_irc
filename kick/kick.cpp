#include "kick.hpp"

void Server::kickCommand(Client& client, const std::vector<std::string>& tokens)
{
    if (tokens.size() < 3)
    {
        sendToClient(client.getFd(), "461 KICK :Not enough parameters\r\n");
        return;
    }

    std::string channelName = tokens[1];
    std::string nickname = tokens[2];

    std::map<std::string, Channel>::iterator chanIt = _channels.find(channelName);
    if (chanIt == _channels.end())
    {
        std::string error = ":ft_irc 403 " + client.getNickname() + " " + channelName + " :No such channel";
        sendToClient(client.getFd(), error);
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
        std::string error = ":ft_irc 482 " + client.getNickname() + " " + channelName + " :You're not channel operator";
        sendToClient(client.getFd(), error);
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
        std::string error = ":ft_irc 401 " + client.getNickname() + " " + nickname + " :No such nick\r\n";
        sendToClient(client.getFd(), error);
        return;
    }

    if (!channel.hasClient(target->getFd()))
    {
        std::string error = ":ft_irc 441 " + client.getNickname() + " " + nickname + " " + channelName + " :They aren't on that channel";
        sendToClient(client.getFd(), error);
        return;
    }

    std::string kickMsg = ":" + client.getNickname() +
                          "!~" +
                          "@localhost KICK " +
                          channelName + " " +
                          target->getNickname() +
                          " :Kicked from channel\r\n";

    channel.broadcast(kickMsg, -1);

    sendToClient(target->getFd(), kickMsg);

    channel.removeClient(target->getFd());
    channel.setmembers(0);
}
#include "../server/Server.hpp"

void Server::inviteCommand(Client& client, const std::vector<std::string>& tokens)
{
    if (tokens.size() < 3)
    {
        sendToClient(client.getFd(), ":ft_irc 461 INVITE :Not enough parameters");
        return;
    }

    std::string nickname = tokens[1];
    std::string channelName = tokens[2];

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

    Client *target = NULL;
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
		std::cout << "hhhh" << std::endl;
        std::string error = ":ft_irc 401 " + client.getNickname() + " " + nickname + " :No such nick";
        sendToClient(client.getFd(), error);
        return;
    }

    channel.addInvitedClient(target);

    std::string inviteMsg = ":" + client.getNickname() +
                            "!~" +
                            "@localhost INVITE " +
                            target->getNickname() + " :" +
                            channelName;

    sendToClient(target->getFd(), inviteMsg);

    std::string confirmMsg = "341 " + client.getNickname() +
                             " " + target->getNickname() +
                             " " + channelName;

    sendToClient(client.getFd(), confirmMsg);
}
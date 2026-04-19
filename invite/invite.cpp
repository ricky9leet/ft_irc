#include "invite.hpp"

void Server::inviteCommand(Client& client, const std::vector<std::string>& tokens)
{
    if (tokens.size() < 3)
    {
        send(client.getFd(), "461 INVITE :Not enough parameters\r\n", 40, 0);
        return;
    }

    std::string nickname = tokens[1];
    std::string channelName = tokens[2];

    // Check if channel exists
    std::map<std::string, Channel>::iterator chanIt = _channels.find(channelName);
    if (chanIt == _channels.end())
    {
        std::string error = "403 " + channelName + " :No such channel\r\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    Channel& channel = chanIt->second;

    // Client must be in channel
    if (!channel.hasClient(client.getFd()))
    {
        std::string error = "442 " + channelName + " :You're not on that channel\r\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    // Client must be operator
    if (!channel.isOperator(client.getFd()))
    {
        std::string error = "482 " + channelName + " :You're not channel operator\r\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    // Find target client by nickname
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
        std::string error = "401 " + nickname + " :No such nick\r\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    channel.addInvitedClient(target);

    // Send invite message to target
    std::string inviteMsg = ":" + client.getNickname() +
                            "!~" +
                            "@localhost INVITE " +
                            target->getNickname() + " :" +
                            channelName + "\r\n";

    send(target->getFd(), inviteMsg.c_str(), inviteMsg.size(), 0);

    // Confirmation to operator
    std::string confirmMsg = "341 " + client.getNickname() +
                             " " + target->getNickname() +
                             " " + channelName + "\r\n";

    send(client.getFd(), confirmMsg.c_str(), confirmMsg.size(), 0);
}
#include "join.hpp"

void Server::joinCommand(Client &client, const std::vector<std::string> &tokens)
{
    if (tokens.size() < 2)
    {
        sendToClient(client.getFd(), "461 JOIN :Not enough parameters");
        return;
    }

    std::string channelName = tokens[1];

    if (channelName.empty() || channelName[0] != '#')
    {
        std::string error = "403 " + channelName + " :No such channel";
        sendToClient(client.getFd(), error);
        return;
    }

    std::map<std::string, Channel>::iterator it = _channels.find(channelName);
    
    if (it == _channels.end())
    {
        _channels.insert(std::make_pair(channelName, Channel(channelName)));
        it = _channels.find(channelName);
        
        it->second.addOperator(client);
    }
    //getting the channel even if its not found
    //fixed by ilyas
    Channel &channel = it->second;
    if (it != _channels.end() && channel.isInviteOnly && !channel.isInvited(client.getFd()))
    {
        sendToClient(client.getFd(), "473 " + channelName + " :Cannot join channel (+i)");
        return;
    }

    if (channel.hasClient(client.getFd()))
        return;

    channel.addClient(client);
    std::string joinmsg = ":" + client.getNickname() +
                          "!~" +
                          "@localhost JOIN :" + channelName;

    channel.broadcast(joinmsg, client.getFd());

    sendToClient(client.getFd(), joinmsg);
}
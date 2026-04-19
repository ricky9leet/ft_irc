#include "join.hpp"

void Server::joinCommand(Client &client, const std::vector<std::string> &tokens)
{
    if (tokens.size() < 2)
    {
        send(client.getFd(), "461 JOIN :Not enough parameters\n", 37, 0);
        return;
    }

    std::string channelName = tokens[1];

    if (channelName.empty() || channelName[0] != '#')
    {
        std::string error = "403 " + channelName + " :No such channel\n";
        send(client.getFd(), error.c_str(), error.size(), 0);
        return;
    }

    std::map<std::string, Channel>::iterator it = _channels.find(channelName);
    Channel &channel = it->second;
    
    if (it == _channels.end())
    {
        _channels.insert(std::make_pair(channelName, Channel(channelName)));
        it = _channels.find(channelName);
        
        it->second.addOperator(client);
    }
    else if (it != _channels.end() && !channel.isInvited(client.getFd()))
    {
        std::string err = "473 " + channelName + " :Cannot join channel (+i)\r\n"; 
        send(client.getFd(),err.c_str()
                    , err.size(), 0);
        return;
    }
     
    // if (channel.hasClient(client.getFd()))
    //     return;

    channel.addClient(client);
    std::string joinmsg = ":" + client.getNickname() +
                          "!~" +
                          "@localhost JOIN :" +
                          channelName + "\n";

    channel.broadcast(joinmsg, client.getFd());

    send(client.getFd(), joinmsg.c_str(), joinmsg.size(), 0);
}
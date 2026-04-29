#include "join.hpp"

std::vector<std::string> split(const std::string &str, char delimiter)
{
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string item;

    while (std::getline(ss, item, delimiter))
        result.push_back(item);

    return result;
}

void Server::joinSingleChannel(Client &client,
                               const std::string &channelName,
                               const std::string &key)
{
    if (channelName.empty() || channelName[0] != '#')
    {
        std::string error = ":ft_irc 403 " + client.getNickname() + " " + channelName + " :No such channel";
        sendToClient(client.getFd(), error);
        return;
    }

    std::map<std::string, Channel>::iterator it = _channels.find(channelName);
    if (it == _channels.end())
    {
        _channels.insert(std::make_pair(channelName, Channel(channelName)));
        it = _channels.find(channelName);

        Channel &newChannel = it->second;

        newChannel.setKey(key);
        newChannel.addClient(client);
        newChannel.addOperator(client);
        newChannel.setmembers(1);

        std::string joinmsg = ":" + client.getNickname() +
                              "!~" + client.getUsername() +
                              "@localhost JOIN :" + channelName;

        sendToClient(client.getFd(), joinmsg);
        return;
    }

    Channel &channel = it->second;

    if (channel.getisInviteOnly() && !channel.isInvited(client.getFd()))
    {
        std::string err = ":ft_irc 473 " + client.getNickname() + " " + channelName + " :Cannot join channel (+i)";
        sendToClient(client.getFd(), err);
        return;
    }
    cout << channel.getKey() << endl;
    cout << key << endl;
    if (channel.hasKey() && channel.getKey() != key)
    {
        sendToClient(client.getFd(), ":ft_irc 475 " + client.getNickname() + " " + channelName + " :Cannot join channel (+k)");
        return;
    }

    if (channel.hasClient(client.getFd()))
        return;
    if (channel.getuserlitmit() != 0 && channel.getmembers() >= channel.getuserlitmit())
    {
        std::string err = ":ft_irc 471 " + client.getNickname() + " " + channelName + " :Cannot join channel (+l)";

        sendToClient(client.getFd(), err);
        return;
    }

    channel.addClient(client);
    channel.setmembers(1);

    if (channel.isInvited(client.getFd()))
        channel.removeInvitedClient(client.getFd());

    std::string joinmsg = ":" + client.getNickname() +
                          "!~" + client.getUsername() +
                          "@localhost JOIN :" + channelName;

    channel.broadcast(joinmsg, client.getFd());
    sendToClient(client.getFd(), joinmsg);
}

void Server::joinCommand(Client &client, const std::vector<std::string> &tokens)
{
    if (tokens.size() < 2)
    {
        sendToClient(client.getFd(), "461 JOIN :Not enough parameters");
        return;
    }
    std::vector<std::string> channels = split(tokens[1], ',');
    std::vector<std::string> keys;
    if (tokens.size() >= 3)
        keys = split(tokens[2], ',');
    for (size_t i = 0; i < channels.size(); i++)
    {
        std::string channelName = channels[i];
        std::string key = "";
        if (i < keys.size())
            key = keys[i];
        joinSingleChannel(client, channelName, key);
    }
}
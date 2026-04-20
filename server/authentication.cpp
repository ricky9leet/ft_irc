#include "Server.hpp"

void Server::handlePASS(int fd, vector<string> &cmd)
{
    Client &client = clients[fd];

    if (client.isRegistered())
        return sendToClient(fd, ":irc 462 * :You may not reregister");

    if (cmd.size() < 2)
        return sendToClient(fd, ":irc 461 PASS :Not enough parameters");

    if (cmd[1] != password)
    {
        sendToClient(fd, ":irc 464 * :Password incorrect");
        removeClient(fd);
        return;
    }

    client.setAuthenticated();
}

void Server::handleNICK(int fd, vector<string> &cmd)
{
    Client &client = clients[fd];

    if (cmd.size() < 2)
        return sendToClient(fd, ":irc 431 * :No nickname given");

    std::string nick = cmd[1];

    if (nick.empty() || nick.length() > 9)
        return sendToClient(fd, ":irc 432 " + nick + " :Erroneous nickname");

    if (getClientByNick(nick))
        return sendToClient(fd, ":irc 433 " + nick + " :Nickname is already in use");

    std::string oldNick = client.getNickname();

    client.setNickname(nick);

    if (!oldNick.empty())
        sendToClient(fd, ":" + oldNick + " NICK :" + nick);

    if (client.isAuthenticated() && client.hasUser() && !client.isRegistered())
    {
        client.setRegistered();
        sendToClient(fd, ":irc 001 " + nick + " :Welcome to the IRC server");
    }
}

void Server::handleUSER(int fd, vector<string> &cmd)
{
    Client &client = clients[fd];

    if (client.isRegistered())
        return sendToClient(fd, ":irc 462 * :You may not reregister");
    if (cmd.size() < 5)
        return sendToClient(fd, ":irc 461 USER :Not enough parameters");

    std::string username = cmd[1];
    std::string realname = cmd[4];

    client.setUser(username);
    client.setRealname(realname);

    if (client.isAuthenticated() && client.hasNick() && !client.isRegistered())
    {
        client.setRegistered();
        sendToClient(fd, ":irc 001 " + client.getNickname() + " :Welcome to the IRC server");
    }
}

void	Server::handlePING(int fd, vector<string> &cmd)
{

}

void	Server::handleQUIT(int fd, vector<string> &cmd)
{

}

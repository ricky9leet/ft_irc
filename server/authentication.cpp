#include "Server.hpp"

void Server::handlePASS(int fd, vector<string> &cmd)
{
    Client &client = clients[fd];

    if (client.isRegistered())
        return sendToClient(fd, ":irc 462 * :You may not reregister2");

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
        return sendToClient(fd, ":irc 462 * :You may not reregister1");
    if (cmd.size() < 5)
        return sendToClient(fd, ":irc 461 USER :Not enough parameters");

// added hostname variable needed for prefix
    std::string username = cmd[1];
    std::string hostname = cmd[3];
    std::string realname = cmd[4];

    client.setUser(username);
    client.setHostname(hostname);
    client.setRealname(realname);

    if (client.isAuthenticated() && client.hasNick() && !client.isRegistered())
    {
        client.setRegistered();
        sendToClient(fd, ":irc 001 " + client.getNickname() + " :Welcome to the IRC server");
    }
}

void	Server::handlePING(int fd, vector<string> &cmd)
{
    if (cmd.size() < 2)
    {
        sendToClient(fd, ":irc PONG irc");
        return;
    }
    sendToClient(fd, ":irc PONG " + cmd[1]);
}

void	Server::handleQUIT(int fd, vector<string> &cmd)
{
    string quit_msg = (cmd.size() > 1) ? cmd[1] : "Client quit";
    
    sendToClient(fd, ":irc QUIT :" + quit_msg);
	for (std::map<string, Channel>::iterator it = _channels.begin(); it != _channels.end(); it++)
	{
		if (it->second.hasClient(fd))
		{
			it->second.removeClient(fd);
			cout << "client removed from channel" << endl;
		}
	}
    removeClient(fd);
}

void	Server::handleWHOIS(int fd, vector<string> &cmd)
{
    if (cmd.size() < 2)
        return sendToClient(fd, ":irc 461 WHOIS :Not enough parameters");
    
    Client *target = getClientByNick(cmd[1]);
    
    if (!target)
        return sendToClient(fd, ":irc 401 " + cmd[1] + " :No such nick/channel");
    
    sendToClient(fd, ":irc 311 " + cmd[1] + " " + target->getUsername() 
        + " localhost * :" + target->getRealname());
    sendToClient(fd, ":irc 318 " + cmd[1] + " :End of WHOIS list");
}
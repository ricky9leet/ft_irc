#include "../server/Server.hpp"

static void confirmRegistration(Client &client, int fd)
{
    client.setRegistered();
    Server::sendToClient(fd, ":ft_irc 001 " + client.getNickname() + " :Welcome to the IRC server");
    cout << client.getNickname() << " has logged in" << endl;
}

void Server::handlePASS(int fd, vector<string> &cmd)
{
    Client &client = clients[fd];

    if (client.isRegistered())
        return sendToClient(fd, ":ft_irc 462 * :You may not reregister");

    if (cmd.size() < 2)
        return sendToClient(fd, ":ft_irc 461 PASS :Not enough parameters");

    if (cmd[1] != password)
    {
        sendToClient(fd, ":ft_irc 464 * :Password incorrect");
        return ;
    }

    client.setAuthenticated();
}

void Server::handleNICK(int fd, vector<string> &cmd)
{
    Client &client = clients[fd];

    if (cmd.size() < 2)
        return sendToClient(fd, ":ft_irc 431 * :No nickname given");

    std::string nick = cmd[1];

    if (nick.empty() || nick.length() > 9)
        return sendToClient(fd, ":ft_irc 432 " + nick + " :Erroneous nickname");

    if (getClientByNick(nick))
        return sendToClient(fd, ":ft_irc 433 " + nick + " :Nickname is already in use");

    string currNick = client.getNickname();
    if (!currNick.empty())
        sendToClient(fd, ":" + currNick + " NICK :" + nick);
    client.setNickname(nick);
    if (client.isAuthenticated() && client.hasUser() && !client.isRegistered())
        confirmRegistration(client, fd);
}

void Server::handleUSER(int fd, vector<string> &cmd)
{
    Client &client = clients[fd];

    if (client.isRegistered())
        return sendToClient(fd, ":ft_irc 462 * :You may not reregister");
    if (cmd.size() < 5)
        return sendToClient(fd, ":ft_irc 461 USER :Not enough parameters");

    client.setUser(cmd[1]);
    client.setHostname(cmd[3]);
    client.setRealname(cmd[4].c_str() + 1);
    if (client.isAuthenticated() && client.hasNick() && !client.isRegistered())
        confirmRegistration(client, fd);
}

void	Server::handlePING(int fd, vector<string> &cmd)
{
    if (cmd.size() < 2)
    {
        sendToClient(fd, ":ft_irc PONG irc");
        return;
    }
    sendToClient(fd, ":ft_irc PONG " + cmd[1]);
}

void	Server::handleQUIT(int fd, vector<string> &cmd)
{
    string quit_msg = (cmd.size() > 1) ? cmd[1].c_str() + 1 : "Client quit";
    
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
        return sendToClient(fd, ":ft_irc 461 WHOIS :Not enough parameters");
    
    Client *target = getClientByNick(cmd[1]);
    
    if (!target)
        return sendToClient(fd, ":ft_irc 401 " + cmd[1] + " :No such nick/channel");
    
    sendToClient(fd, ":ft_irc 311 " + cmd[1] + " " + target->getUsername() 
        + " localhost * :" + target->getRealname());
    sendToClient(fd, ":ft_irc 318 " + cmd[1] + " :End of WHOIS list");
}
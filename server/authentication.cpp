#include "Server.hpp"

void	Server::handlePASS(int fd, vector<string> &cmd)
{
    if (clients[fd].isRegistered())
        sendToClient(fd, ":irc 462 * :You may not reregister");
    else if (cmd.size() < 2)
        sendToClient(fd, ":irc 461 PASS :Not enough paramaters");
    else if (cmd[1] != password)
    {
        sendToClient(fd, ":irc 464 * :Password incorrect");
        removeClient(fd);
        throw runtime_error("password incorrect");
    }
    else 
    {
        sendToClient(fd, ":irc Password correct");
        clients[fd].setAuthenticated();
    }
}

void	Server::handleNICK(int fd, vector<string> &cmd)
{

}

void	Server::handleUSER(int fd, vector<string> &cmd)
{

}

void	Server::handlePING(int fd, vector<string> &cmd)
{

}

void	Server::handleQUIT(int fd, vector<string> &cmd)
{

}

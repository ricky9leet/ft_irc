/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   privatemsg.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iltellat <iltellat@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 16:01:07 by hnemmass          #+#    #+#             */
/*   Updated: 2026/04/29 18:54:14 by iltellat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <vector>
#include <sys/socket.h>
#include "Errors.hpp"
#include "../channel/Channel.hpp"
#include "Server.hpp"

std::vector<std::string> splitUsers(std::string s)
{
	std::string str;
	std::vector<std::string> result;

	for(int i = 0; i < s.length(); i++)
	{
		if (s[i] == ',')
		{
			result.push_back(str);
			str.clear();
		}
		else
			str += s[i];
	}
	result.push_back(str);
	return (result);
}

std::string Server::splitMsg(std::string &line)
{
	std::string msg;

	for(int i = 0; i < line.length(); i++)
	{
		if (line[i] == ':')
		{
			msg = line.substr(i + 1);
			return (msg);
		}
	}
	return (msg);
}

void Server::handleprvmsg(int fd, std::vector<std::string> &param)
{
	if (param.size() == 1)
	{
		sendToClient(fd, ":ft_irc 411 " + clients[fd].getNickname() + " " + ERR_NORECIPIENT);
		return ;
	}
	
	if (param.size() == 2)
	{
		if (param[1][0] == ':')
			sendToClient(fd, ":ft_irc 411 " + clients[fd].getNickname() + " " + ERR_NORECIPIENT);
		else
			sendToClient(fd, ":ft_irc 412 " + clients[fd].getNickname() + " " + ERR_NOTEXTTOSEND);
		return ;
	}

	if (param[2][0] != ':')
	{
		sendToClient(fd, ":ft_irc 412 " + clients[fd].getNickname() + " " + ERR_NOTEXTTOSEND);
		return ;
	}
	
	std::vector<std::string> users = splitUsers(param[1]);
	std::string msg = splitMsg(param[2]);
	for(std::vector<std::string>::iterator it = users.begin(); it != users.end(); it++)
	{
		if ((*it)[0] == '#')
		{
			if (!_channels.count(*it))
			{
				sendToClient(fd, ":ft_irc 401 " + clients[fd].getNickname() + " " + *it + " "+ ERR_NOSUCHNICK);
				continue;
			}
			/*
				for channels msg should be like:
				:nick!user@localhost PRIVMSG #channel :hello everyone
				This way client knows where to direct the message exactly hit kayb9a 3ndk l7e9 tsift direct msg 3adi
			*/
			string format = ":" + clients[fd].getNickname() + "!"
							+ clients[fd].getUsername() + "@localhost PRIVMSG " + *it + " :" + msg;
			_channels[*it].broadcast(format, fd);
		}
		else
		{
			Client *dest = getClientByNick(*it);
			if (!dest)
			{
				string kk = ":ft_irc 401 " + clients[fd].getNickname() + " : "  + *it;
				sendToClient(fd, kk);
				continue;
			}
			
			std::string format = ":" + clients[fd].getNickname() + " PRIVMSG " + *it + " :" + msg;
			sendToClient(dest->getFd(), format);
		}
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   privatemsg.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnemmass <hnemmass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 16:01:07 by hnemmass          #+#    #+#             */
/*   Updated: 2026/04/22 17:29:05 by hnemmass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <vector>
#include <sys/socket.h>
#include "Errors.hpp"
#include "channel/Channel.hpp"
#include "Server.hpp"

// void sendToClient(int fd, const std::string &msg)
// {
// 	send(fd, msg.c_str(), msg.size(), 0);
// }

std::vector<std::string> splitUsers(std::string s)
{
	std::string str;
	std::vector<std::string> result;

	for(int i = 0; i < s.length(); i++)
	{
		if (i == ',')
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

std::string splitMsg(std::string &line)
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

void Server::handleprvmsg(int fd, std::vector<std::string> &param, std::string &line)
{
	if (param.size() == 1)
	{
		sendToClient(fd, ERR_NORECIPIENT);
		return ;
	}
	
	if (param.size() == 2)
	{
		if (param[1][0] == ':')
			sendToClient(fd, ERR_NORECIPIENT);
		else
			sendToClient(fd, ERR_NOTEXTTOSEND);
		return ;
	}

	if (param[2][0] != ':')
	{
		sendToClient(fd, ERR_NOTEXTTOSEND);
		return ;
	}
	
	std::vector<std::string> users = splitUsers(param[1]);
	std::string msg = splitMsg(line);
	for(std::vector<std::string>::iterator it = users.begin(); it != users.end(); it++)
	{
		if ((*it)[0] == '#')
		{
			if (!_channels.count(*it))
			{
				sendToClient(fd, ERR_NOSUCHNICK);
				return ;
			}
			_channels[*it].broadcast(msg, fd);
		}
		else
		{
			Client *dest = getClientByNick(*it);
			if (!dest)
			{
				sendToClient(fd, ERR_NOSUCHNICK);
				return ;
			}
			sendToClient(dest->getFd(), msg);
		}
	}
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   privatemsg.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnemmass <hnemmass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 16:01:07 by hnemmass          #+#    #+#             */
/*   Updated: 2026/05/10 17:06:55 by hnemmass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Errors.hpp"
#include "../server/Server.hpp"

std::vector<std::string> splitUsers(std::string s)
{
	std::string str;
	std::vector<std::string> result;

	for(size_t i = 0; i < s.length(); i++)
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

	for(size_t i = 0; i < line.length(); i++)
	{
		if (line[i] == ':')
		{
			msg = line.substr(i + 1);
			return (msg);
		}
	}
	return (msg);
}

int checkDCC(std::string &msg)
{
	std::istringstream ss(msg);
	std::string word;

	ss >> word;
	word.erase(std::remove(word.begin(), word.end(), '\x01'), word.end());
	if (word == "DCC")
		return (0);
	return (1);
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

			if (!_channels[*it].hasClient(fd))
			{
        		sendToClient(fd, ":ft_irc 442 " + clients[fd].getNickname() + " " + param[1] + " " + ERR_NOTONCHANNEL);
				continue;
			}

			if (!checkDCC(msg))
			{
				sendToClient(fd, ":ft_irc 404 " + clients[fd].getNickname() + " " + *it + " "+ ERR_CANNOTSENDTOCHAN);
				continue;
			}

			string format = ":" + clients[fd].getNickname() + "!"
							+ clients[fd].getUsername() + "@localhost PRIVMSG " + *it + " :" + msg;
			_channels[*it].broadcast(format, fd);
		}
		else
		{
			Client *dest = getClientByNick(*it);
			if (!dest)
			{
				string msg = ":ft_irc 401 " + clients[fd].getNickname() + " : "  + *it;
				sendToClient(fd, msg);
				continue;
			}
			
			std::string format = ":" + clients[fd].getNickname() + " PRIVMSG " + *it + " :" + msg;
			sendToClient(dest->getFd(), format);
		}
	}
}
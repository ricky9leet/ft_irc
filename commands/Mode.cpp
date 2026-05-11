/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mode.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnemmass <hnemmass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 22:27:17 by hnemmass          #+#    #+#             */
/*   Updated: 2026/05/11 16:07:18 by hnemmass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../server/Server.hpp"
#include "Errors.hpp"

void Server::handleMode(int fd, std::vector<std::string> &param)
{
    if (param.size() == 1)
    {
        sendToClient(fd, ":ft_irc 461 " + clients[fd].getNickname() + " MODE " + ERR_NEEDMOREPARAMS);
        return ;
    }

    if (param[1][0] != '#')
	{
		if (param[1] == clients[fd].getNickname())
        	return;
        sendToClient(fd, ":ft_irc 502 " + clients[fd].getNickname() + " :Cant change mode for other users");
		return;
	}
    
    if (!_channels.count(param[1]))
    {
        sendToClient(fd, ":ft_irc 403 " + clients[fd].getNickname() + " " + param[1] + " " + ERR_NOSUCHCHANNEL);
        return ;
    }
    
    if (!_channels[param[1]].hasClient(fd))
    {
        sendToClient(fd, ":ft_irc 442 " + clients[fd].getNickname() + " " + param[1] + " " + ERR_NOTONCHANNEL);
        return ;
    }
    
    if (param.size() == 2)
    {
        sendToClient(fd, ":ft_irc 324 " + clients[fd].getNickname() + " " + param[1] + " " + _channels[param[1]].getModesString());
        return ;
    }

    if (!_channels[param[1]].isOperator(fd))
    {
        sendToClient(fd, ":ft_irc 482 " + clients[fd].getNickname() + " " + param[1] + " " +  ERR_CHANOPRIVSNEEDED);
        return ;
    }

    std::string modeStr = param[2];
    size_t paramIdx = 3;
    bool mode = true;
    bool lastMode = true;
    std::string appliyedModes;
    std::string appliyedParams;
    
    if (modeStr.empty() || (modeStr[0] != '+' && modeStr[0] != '-'))
    {
        sendToClient(fd, ":ft_irc 472 " + clients[fd].getNickname() + " " + modeStr[0] + " " + ERR_UNKNOWNMODE);
        return ;
    }    
    
    for(size_t i = 0; i < modeStr.length(); i++)
    {
        char m = modeStr[i];
        if (m == '+') {mode = true; continue;}
        else if (m == '-') {mode = false; continue;}
        
        switch(m)
        {
            case ('i'):
            {
                _channels[param[1]].setInviteOnly(mode);
                if (appliyedModes.empty() || lastMode != mode)
                {
                    if (mode == true) {appliyedModes += "+";}
                    else {appliyedModes += "-";}
                    lastMode = mode;
                }
                appliyedModes += "i";
                break;
            }
            case ('t'):
            {
                _channels[param[1]].setTopicRestriction(mode);
                if (appliyedModes.empty() || lastMode != mode)
                {
                    if (mode == true) {appliyedModes += "+";}
                    else {appliyedModes += "-";}
                    lastMode = mode;
                }
                appliyedModes += "t";
                break;
            }
            case ('k'):
            {
                if (mode)
                {
                    if (paramIdx >= param.size())
                    {
                        sendToClient(fd, ":ft_irc 461 " + clients[fd].getNickname() + " MODE " + ERR_NEEDMOREPARAMS);
                        break;
                    }
                    std::string key = param[paramIdx++];
                    _channels[param[1]].setKey(key);
                    if (appliyedModes.empty() || lastMode != mode)
                    {
                        appliyedModes += "+";
                        lastMode = mode;
                    }
                    appliyedParams += " " + key;
                }
                else
                {
                    _channels[param[1]].setKey("");
                    if (appliyedModes.empty() || lastMode != mode)
                    {
                        appliyedModes += "-";
                        lastMode = mode;
                    }
                }
                appliyedModes += "k";
                break;
            }
            case ('o'):
            {
                if (paramIdx >= param.size())
                {
                    sendToClient(fd, ":ft_irc 461 " + clients[fd].getNickname() + " MODE " + ERR_NEEDMOREPARAMS);
                    break;
                }
                std::string clientnick = param[paramIdx++];
                Client *targetClient = getClientByNick(clientnick);
                if (!targetClient || !_channels[param[1]].hasClient(targetClient->getFd()))
                {
                    sendToClient(fd, ":ft_irc 401 " + clients[fd].getNickname() + " " + clientnick + " " + ERR_NOSUCHNICK);
                    break;
                }
                if (mode)
                    _channels[param[1]].addOperator(*targetClient);
                else
                    _channels[param[1]].removeOperator((*targetClient).getFd());
                if (appliyedModes.empty() || lastMode != mode)
                {
                    if (mode == true) {appliyedModes += "+";}
                    else {appliyedModes += "-";}
                    lastMode = mode;
                }
                appliyedModes += "o";
                appliyedParams += " " + clientnick;
                break;
            }
            case ('l'):
            {
                if (mode)
                {
                    if (paramIdx >= param.size())
                    {
                        sendToClient(fd, ":ft_irc 461 " + clients[fd].getNickname() + " MODE " + ERR_NEEDMOREPARAMS);
                        break;
                    }
                    std::stringstream ss(param[paramIdx++]);
                    int i;
                    char extra;
                    if (!(ss >> i) || (ss >> extra) || i <= 0)
					{
						sendToClient(fd, ":ft_irc 461 " + clients[fd].getNickname() + " MODE :Invalid limit parameter");
                        break;
					}
					_channels[param[1]].setLimit(i);
                    if (appliyedModes.empty() || lastMode != mode)
                    {
                        appliyedModes += "+";
                        lastMode = mode;
                    }
                    std::ostringstream s;
                    s << i;
                    appliyedParams += " " + s.str();
                }
                else
                {
                    _channels[param[1]].setLimit(0);
                    if (appliyedModes.empty() || lastMode != mode)
                    {
                        appliyedModes += "-";
                        lastMode = mode;
                    }
                }
                appliyedModes += 'l';
				break;
            }
            default:
            {
                sendToClient(fd, ":ft_irc 472 " + clients[fd].getNickname() + " " + m + " " + ERR_UNKNOWNMODE);
                break;
            }
        }
    }
    if (!appliyedModes.empty())
    {
        std::string finalMsg = ":" + getPrefix(fd) + " MODE " + param[1] + " " + appliyedModes + appliyedParams;
        _channels[param[1]].broadcast(finalMsg, fd);
        sendToClient(fd, finalMsg);
    }
}
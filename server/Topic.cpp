/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Topic.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnemmass <hnemmass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 16:31:45 by hnemmass          #+#    #+#             */
/*   Updated: 2026/04/27 15:40:18 by hnemmass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "privatemsg.cpp"
#include "Server.hpp"

void Server::handleTopic(int fd, std::vector<std::string> &param, std::string &line)
{
    if (param.size() == 1)
    {
        sendToClient(fd, ":ft_irc 461 " + clients[fd].getNickname() + " MODE " + ERR_NEEDMOREPARAMS);
        return ;
    }
    
    if (!_channels.count(param[1]))
    {
        sendToClient(fd, ":ft_irc 403 " + clients[fd].getNickname() + " " + param[1] + " " + ERR_NOSUCHCHANNEL);
        return;
    }
    
    if (!_channels[param[1]].hasClient(fd))
    {
        sendToClient(fd, ":ft_irc 442 " + clients[fd].getNickname() + " " + param[1] + " " + ERR_NOTONCHANNEL);
        return ;
    }
    
    if (param.size() == 2)
    {
        if (_channels[param[1]].getTopic().empty())
            sendToClient(fd, ":ft_irc 331 " + clients[fd].getNickname() + " " + param[1] + " " + RPL_NOTOPIC);
        else
            sendToClient(fd, _channels[param[1]].getTopic());
        return ;
    }
    
    if (!_channels[param[1]].isOperator(fd) && _channels[param[1]].isTopicRestricted())
    {
        sendToClient(fd, ERR_CHANOPRIVSNEEDED);
        return ;
    }

    if (param[2][0] != ':')
    {
        _channels[param[1]].setTopic(param[2]);
        _channels[param[1]].broadcast((clients[fd].getNickname() + " TOPIC " + param[1] + " : " + param[2]), fd);
        return ;
    }
    
    std::string new_topic = splitMsg(line);
    _channels[param[1]].setTopic(new_topic);
    _channels[param[1]].broadcast((clients[fd].getNickname() + " TOPIC " + param[1] + " : " + new_topic), fd);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mode.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnemmass <hnemmass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 22:27:17 by hnemmass          #+#    #+#             */
/*   Updated: 2026/04/19 00:42:26 by hnemmass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "privatemsg.cpp"

void Server::handleMode(int fd, std::vector<std::string> &param)
{
    if (param.size() == 1)
    {
        sendToClient(fd, ERR_NEEDMOREPARAMS);
        return ;
    }
    
    if (!_channels.count(param[1]))
    {
        sendToClient(fd, ERR_NOSUCHCHANNEL);
        return ;
    }
    
    if (!_channels[param[1]].hasClient(fd))
    {
        sendToClient(fd, ERR_NOTONCHANNEL);
        return ;
    }
    
    if (param.size() == 2)
    {
        sendToClient(fd, _channels[param[1]].getModesString());
        return ;
    }
}
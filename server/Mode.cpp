/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Mode.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnemmass <hnemmass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 22:27:17 by hnemmass          #+#    #+#             */
/*   Updated: 2026/04/20 01:45:20 by hnemmass         ###   ########.fr       */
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

    if (!_channels[param[1]].isOperator(fd))
    {
        sendToClient(fd, ERR_CHANOPRIVSNEEDED);
        return ;
    }

    std::string modeStr = param[2];
    int paramIdx = 3;
    bool mode = true;
    bool lastMode = true;
    std::string appliyedModes;
    
    if (modeStr.empty() || (modeStr[0] != '+' && modeStr[0] != '-'))
    {
        sendToClient(fd, ERR_UNKNOWNMODE);
        return ;
    }    
    
    for(int i; i < modeStr.length(); i++)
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
            case ('o'):
            case ('l'):
            default:
        }
    }
}
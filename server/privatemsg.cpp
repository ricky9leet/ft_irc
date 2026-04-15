/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   privatemsg.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnemmass <hnemmass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 16:01:07 by hnemmass          #+#    #+#             */
/*   Updated: 2026/04/15 18:40:30 by hnemmass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <vector>
#include <sys/socket.h>
#include "Errors.hpp"

void sendToClient(int fd, const std::string &msg)
{
	send(fd, msg.c_str(), msg.size(), 0);
}

void handleprvmsg(int fd, std::vector<std::string> &param, std::string &line)
{
	if (param.size() == 1)
		sendToClient(fd, ERR_NORECIPIENT);
	if (param.size() == 2)
	{
		if (param[1][0] == ':')
			sendToClient(fd, ERR_NORECIPIENT);
		else
			sendToClient(fd, ERR_NOTEXTTOSEND);
	}
	
}
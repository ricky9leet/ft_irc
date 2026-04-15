/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   privatemsg.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnemmass <hnemmass@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 16:01:07 by hnemmass          #+#    #+#             */
/*   Updated: 2026/04/15 17:00:19 by hnemmass         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <vector>

void handleprvmsg(int fd, std::vector<std::string> &param, std::string &line)
{
	if (param.size() == 1)
		std::cout 
}
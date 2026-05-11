#pragma once

//privmsg errors
#define ERR_NORECIPIENT ":No recipient given (PRIVMSG)"
#define ERR_NOTEXTTOSEND ":No text to send"
#define ERR_CANNOTSENDTOCHAN ":Cannot send to channel"
#define ERR_WILDTOPLEVEL ":Wildcard in toplevel domain"
#define ERR_NOSUCHNICK ":No such nick/channel"
#define ERR_NOTOPLEVEL ":No toplevel domain specified"

//topic errors
#define ERR_NEEDMOREPARAMS ":Not enough parameters"
#define RPL_NOTOPIC ":No topic is set"
#define ERR_CHANOPRIVSNEEDED ":You're not channel operator"
#define ERR_NOTONCHANNEL ":You're not on that channel"
#define ERR_NOSUCHCHANNEL ":No such channel"

//mode errors
#define ERR_UNKNOWNMODE ":is unknown mode char to me"

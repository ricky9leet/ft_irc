#pragma once

//<> needs to be replaced 
//privmsg errors
#define ERR_NORECIPIENT ":No recipient given (<command>)"
#define ERR_NOTEXTTOSEND ":No text to send"
#define ERR_CANNOTSENDTOCHAN "<channel name> :Cannot send to channel"
#define ERR_WILDTOPLEVEL "<mask> :Wildcard in toplevel domain"
#define ERR_NOSUCHNICK ":No such nick/channel"
#define RPL_AWAY "<nick> :<away message>"
#define ERR_NOTOPLEVEL "<mask> :No toplevel domain specified"
#define ERR_TOOMANYTARGETS "<target> :Duplicate recipients. No message \ delivered"

//topic errors
#define ERR_NEEDMOREPARAMS ":Not enough parameters"
#define RPL_NOTOPIC "<channel> :No topic is set"
#define ERR_CHANOPRIVSNEEDED ":You're not channel operator"
#define ERR_NOTONCHANNEL ":You're not on that channel"
#define ERR_NOSUCHCHANNEL ":No such channel"

//mode errors
#define ERR_UNKNOWNMODE "<char> :is unknown mode char to me"

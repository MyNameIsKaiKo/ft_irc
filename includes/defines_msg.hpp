#pragma once

// error messages
#define ERR_PASSWDMISMATCH(client) std::string(":" + SERVNAME + " 464 " + client.getNickname() + " :Invalid Password\r\n")
#define ERR_NICKNAMEINUSE(client) std::string(":" + SERVNAME + " 433 " + client.getNickname() + " :This nickname is already in use on the network\r\n")
#define ERR_ERRONEUSNICKNAME(client) std::string(":" + SERVNAME + " 432 " + client.getNickname() + " :There is at least an invalid charactere\r\n")
#define ERR_NONICKNAMEGIVEN std::string(":" + SERVNAME + " 431 " + ":The <nickname> parameter was not received\r\n")
#define ERR_ALREADYREGISTERED std::string(":" + SERVNAME + " 462 " + ":Once registration is complete, you can no longer use the USER command\r\n")
#define ERR_NOTREGISTERED(client) std::string(":" + SERVNAME + " 451 " + client.getNickname() + " :You have not register\r\n")
#define ERR_USERNOTINCHANNEL(client, channel) std::string(":" + SERVNAME + " 441 " + client.getNickname() + " " + channel.getName() + " :They aren't on that channel\r\n")
#define ERR_CHANNELISFULL(client, channel) std::string(":" + SERVNAME + " 471 " + client.getNickname() + " " + channel.getName() + " :Cannot join channel (+l)\r\n")
#define ERR_INVITEONLYCHAN(client, channel) std::string(":" + SERVNAME + " 473 " + client.getNickname() + " " + channel.getName() + " :Cannot join channel (+i)\r\n")
#define ERR_BADCHANNELKEY(client, channel) std::string(":" + SERVNAME + " 475 " + client.getNickname() + " " + channel.getName() + " :Cannot join channel (+k)\r\n")
#define ERR_USERONCHANNEL(client, invited, channel) std::string(":" + SERVNAME + " 443 " + client.getNickname() + " " + invited.getNickname() + " " + channel.getName() + " :is already on channel\r\n")
#define ERR_NOSUCHNICK(client, nickname) std::string(":" + SERVNAME + " 401 " + client.getNickname() + " " + nickname + " :No such nick\r\n")
#define ERR_NOSUCHCHANNEL(client, channel) std::string(":" + SERVNAME + " 403 " + client.getNickname() + " " + channel + " :No such channel\r\n")
#define ERR_NOTONCHANNEL(client, channel) std::string(":" + SERVNAME + " 442 " + client.getNickname() + " " + channel.getName() + " :You're not on that channel\r\n")
#define ERR_CHANOPRIVSNEEDED(client, channel) std::string(":" + SERVNAME + " 481 " + client.getNickname() + " " + channel.getName() + " :You're not channel operator\r\n")
#define ERR_NEEDMOREPARAMS(client, command) std::string(":" + SERVNAME + " 461 " + client.getNickname() + " " + command + " :Not enough parameters\\r\n")
#define ERR_NOTEXTTOSEND(client) std::string(":" + SERVNAME + " 412 " + client.getNickname() + ":No text to send\r\n")
#define ERR_UMODEUNKNOWNFLAG(client) std::string(client.getNickname() + " :" + SERVNAME + " 501 Unknown MODE flag\r\n")
#define ERR_INVALIDKEY(client) std::string(client.getNickname() +  ": Key is not well-formed\r\n")

//other messages
#define SETNICKNAME(client, lastNickname) std::string(":" + lastNickname + "!" + client.getUsername() + "@" + SERVNAME + " NICK " + client.getNickname() + "\r\n")
#define RPL_WELCOME std::string("client :Welcome to the " + SERVNAME + "Network, " + client.getNickname() + "[!" + client.getUsername() + "@" + SERVNAME + "]\r\n")
#define DEFAULTREALUSERNAME std::string("client :Your username and realname have been set by default to your nickname\r\n")
#define SETREALUSERNAME(client) std::string(":" + SERVNAME + " your username is " + client.getUsername() + " your realname is " + client.getRealname() + "\r\n")
#define KICKMESSAGE(client, kicked, channel, reason) std::string(":" + client.getNickname() + "!" + client.getUsername() + "@" + SERVNAME + " KICK " + channel.getName() + " " + kicked.getNickname() + " :" + reason + "\r\n")
#define PRIVMSG(client, target, message) std::string(":" + client.getNickname() + "!" + client.getUsername() + "@" + SERVNAME + " PRIVMSG " + target + " :" + message + "\r\n")

//mode
#define ERR_UNKNOWNMODE(client, modechar) std::string(client.getNickname() + " " + modechar + " : is unknown mode char to me ('-' or '+')\r\n")
#define RPL_CHANNELMODEIS(client) std::string(":" + SERVNAME + " 324 " + client.getNickname() + \
	" On all channels, the currently available modes are 'i' 't' 'k' 'o' and 'l'. The possible arguments are '-' to remove and '+' to set. Ask the bot for more information\r\n")
#define	CHANGEMODE(client, mode, channel) std::string(":" + client.getNickname() + "!" + client.getUsername() + "@" + SERVNAME + " MODE " + channel + " " + mode + "\r\n")
#define CHANGEMDP(client, newmdp) std::string(":" + client.getNickname() + " sets channel keyword to " + newmdp + "\r\n")
#define LASTOPERATOR std::string(":WARNING :There will no longer be any operators on this channel, the rules currently in place will remain as they are\r\n")
#define ADDOPERATOR(client, newOperator) std::string(":" + client.getNickname() + " gives channel operator status to " + newOperator + "\r\n")
#define SUPPOPERATOR(client, newOperator) std::string(":" + client.getNickname() + " removes channel operator status from " + newOperator + "\r\n")

//messages sent after joining a channel
#define JOINMSG(client, channel) std::string(":" + client.getNickname() + "!" + client.getUsername() + "@" + SERVNAME + " JOIN " + channel.getName() + "\r\n")
#define RPL_TOPIC(client, channel) std::string(":" + SERVNAME + " 332 " + client.getNickname() + " " + channel.getName() + " :" + channel.getTopic() + "\r\n")
#define RPL_NOTOPIC(client, channel) std::string(":" + SERVNAME + " 331 " + client.getNickname() + " " + channel.getName() + " :No topic is set\r\n")
#define RPL_NAMREPLY(client, channel) std::string(":" + SERVNAME + " 353 " + client.getNickname() + " = " + channel.getName() + " :")
#define RPL_ENDOFNAMES(client, channel) std::string(":" + SERVNAME + " 366 " + client.getNickname() + " " + channel.getName() + " :End of /NAMES list\r\n")
#define RPL_INVITING(client, invited, channel) std::string(":" + SERVNAME + " 341 " + client.getNickname() + " " + invited.getNickname() + " " + channel.getName() + "\r\n")
#define RPL_INVITELIST(client, channel) std::string(":" + SERVNAME + " 336 " + client.getNickname() + " " + channel.getName() + "\r\n")
#define RPL_ENDOFINVITELIST(client) std::string(":" + SERVNAME + " 337 " + client.getNickname() + " :End of /NAMES list\r\n")

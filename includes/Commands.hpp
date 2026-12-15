#ifndef COMMANDS_HPP
# define COMMANDS_HPP

# include <iostream>
# include <map>
# include "Client.hpp"
# include "Message.hpp"
# include <sys/socket.h>
# include <cstring>

# define SERVNAME std::string("localhost")
# define NB_MODE 5

class Channel;

class Commands {
	public:
		static void	Pass(Client &client, const std::string passwrd);
		static void	Nick(Client &client, const std::string nickname);
		static void	User(Client &client, const std::string username, const std::string realname);
		static void Join(Client &client, const std::string channelName, const std::string password);
		static void Mode(Client &client, const std::string channelName, const std::string mode, const std::string arg);
		static void Invite(Client &client, const std::string channelName, const std::string nickname);
		static void Topic(Client &client, const std::string& channelName, std::string& topic);
		static void Kick(Client &client, const std::string& channelName, const std::string& nickname, std::string& reason);
		static void Privmsg(Client &client, const std::string& target, const std::string& message);
		static void Part(Client& client, const std::string channel, const std::string reason);
		static void Quit(Client& client, const std::string reason);
};

void	dispatchCommand(Message& msg, Client& client);
void	ft_send(const int& fd, const std::string& msg);

#endif

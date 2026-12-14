#include "Header.hpp"
#include "defines_msg.hpp"

void	dispatchCommand(Message& msg, Client& client)
{
	std::string					cmd = msg.getCommand();
	std::vector<std::string>	params = msg.getParams();
	std::string					empt;

	if (cmd == "PASS")
	{
		if (params.empty())
		{
			ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "PASS"));
			return ;
		}
		Commands::Pass(client, params[0]);
	}
	else if (cmd == "NICK")
	{
		Commands::Nick(client, params.empty() ? "" : params[0]);
	}
	else if (cmd == "USER")
	{
		if (params.size() < 4)
		{
			ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "USER"));
			return ;
		}
		Commands::User(client, params[0], params[3]);
	}
	else if (cmd == "JOIN")
	{
		if (params.empty())
			ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "JOIN"));
		else
			Commands::Join(client, params[0], params.size() < 2 ? "" : params[1]);
	}
	else if (cmd == "INVITE")
	{
		if (params.empty())
			Commands::Invite(client, empt, empt);
		else if (params.size() < 2)
			ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "INVITE"));
		else
			Commands::Invite(client, params[0], params[1]);
	}
	else if (cmd == "TOPIC")
	{
		if (params.empty())
			ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "TOPIC"));
		else
			Commands::Topic(client, params[0], params.size() == 1 ? empt : params[1]);
	}
	else if (cmd == "KICK")
	{
		if (params.empty() || params.size() < 2)
			ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "KICK"));
		else
			Commands::Kick(client, params[0], params[1], params.size() == 2 ? empt : params[2]);
	}
	else if (cmd == "PRIVMSG")
	{
		if (params.empty())
			ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "PRIVMSG"));
		else if (params.size() < 2)
			ft_send(client.getFd(), ERR_NOTEXTTOSEND(client));
		else
			Commands::Privmsg(client, params[0], params[1]);

	}
	else if (cmd == "MODE")
	{
		if (params.size() < 2)
			ft_send(client.getFd(), RPL_CHANNELMODEIS(client));
		else if (params.size() == 2)
			Commands::Mode(client, params[0], params[1], empt);
		else if (params.size() == 3)
			Commands::Mode(client, params[0], params[1], params[2]);
		else
			std::cout << "send an error" << std::endl;
	}
	else if (cmd == "PART")
	{
		if (params.empty())
			ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "PART"));
		else if (params.size() == 1)
			Commands::Part(client, params[0], empt);
		else
			Commands::Part(client, params[0], params[1]);
	}
}

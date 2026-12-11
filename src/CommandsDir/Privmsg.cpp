#include "Header.hpp"
#include "defines_msg.hpp"

void Commands::Privmsg(Client &client, const std::string& target, const std::string& message)
{
	if (target[0] == '#')
	{
		try
		{
			Channel& channel = NETWORK->getChannel(target);
			if (!channel.isOnChannel(client))
			{
				ft_send(client.getFd(), ERR_NOTONCHANNEL(client, channel));
				return ;
			}
		for (std::map<int, Client&>::iterator it = channel.getOperators().begin(); it != channel.getOperators().end(); it++)
		{
			if (it->second.getFd() != client.getFd())
				ft_send(it->second.getFd(), PRIVMSG(client, channel.getName(), message));
		}
		for (std::map<int, Client&>::iterator it = channel.getMembers().begin(); it != channel.getMembers().end(); it++)
		{
			if (it->second.getFd() != client.getFd())
				ft_send(it->second.getFd(), PRIVMSG(client, channel.getName(), message));
		}

		}
		catch (const NetworkData::ChannelNotFound& e)
		{
			ft_send(client.getFd(), ERR_NOSUCHCHANNEL(client, target));
		}
	}
	else
	{
		try
		{
			Client& targetCli = NETWORK->getClient(target);
			ft_send(targetCli.getFd(), PRIVMSG(client, targetCli.getNickname(), message));
		}
		catch (const NetworkData::ClientNotFound& e)
		{
			ft_send(client.getFd(), ERR_NOSUCHNICK(client, target));
		}
	}
}

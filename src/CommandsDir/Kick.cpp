#include "Header.hpp"

void Commands::Kick(Client &client, const std::string &channelName, const std::string &nickname, std::string &reason)
{
	try
	{
		Channel& channel = NETWORK->getChannel(channelName);
		Client& kicked = NETWORK->getClient(nickname);

		if (!channel.isOnChannel(client))
		{
			ft_send(client.getFd(), ERR_NOTONCHANNEL(client, channel));
			return ;
		}
		if (!channel.isOnChannel(kicked))
		{
			ft_send(client.getFd(), ERR_USERNOTINCHANNEL(client, channel));
			return ;
		}
		if (!channel.isOperator(client))
		{
			ft_send(client.getFd(), ERR_CHANOPRIVSNEEDED(client, channel));
			return ;
		 }
		for (std::map<int, Client&>::iterator it = channel.getOperators().begin(); it != channel.getOperators().end(); it++)
		{
			std::cout << "coucou 2" << std::endl;
			ft_send(it->second.getFd(), KICKMESSAGE(client, kicked, channel, reason));
		}
		for (std::map<int, Client&>::iterator it = channel.getMembers().begin(); it != channel.getMembers().end(); it++)
		{
			std::cout << "coucou" << std::endl;
			ft_send(it->second.getFd(), KICKMESSAGE(client, kicked, channel, reason));
		}
		if (channel.isOperator(kicked))
			channel.removeOperator(kicked.getFd());
		else
			channel.removeMember(kicked.getFd());
	}
	catch (const NetworkData::ChannelNotFound& e)
	{
		ft_send(client.getFd(), ERR_NOSUCHCHANNEL(client, channelName));
	}
	catch (const NetworkData::ClientNotFound& e)
	{
		ft_send(client.getFd(), ERR_NOSUCHNICK(client, nickname));
	}
}

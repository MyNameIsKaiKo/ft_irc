#include "Header.hpp"

void Commands::Topic(Client &client, const std::string& channelName, std::string& topic)
{
	try
	{
		Channel& channel = NETWORK->getChannel(channelName);
		if (!channel.isOnChannel(client))
		{
			ft_send(client.getFd(), ERR_NOTONCHANNEL(client, channel));
			return ;
		}
		if (topic.empty())
		{
			if (channel.getTopic().empty())
				ft_send(client.getFd(), RPL_NOTOPIC(client, channel));
			else
				ft_send(client.getFd(), RPL_TOPIC(client, channel));
		}
		if (channel.getTopicStatus() && !channel.isOperator(client))
		{
			ft_send(client.getFd(), ERR_CHANOPRIVSNEEDED(client, channel));
			return ;
		}
		channel.setTopic(topic);
		for (std::map<int, Client&>::iterator it = channel.getOperators().begin(); it != channel.getOperators().end(); it++)
			ft_send(it->second.getFd(), RPL_TOPIC(client, channel));
		for (std::map<int, Client&>::iterator it = channel.getMembers().begin(); it != channel.getMembers().end(); it++)
			ft_send(it->second.getFd(), RPL_TOPIC(client, channel));

	}
	catch (const NetworkData::ChannelNotFound& e)
	{
		ft_send(client.getFd(), ERR_NOSUCHCHANNEL(client, channelName));
	}
}

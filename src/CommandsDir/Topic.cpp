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
		if (!channel.isOperator(client))
		{
			ft_send(client.getFd(), ERR_NOTCHANNELOPERATOR(client, channel));
			return ;
		}
		channel.setTopic(topic);
	}
	catch (const NetworkData::ChannelNotFound& e)
	{
		ft_send(client.getFd(), ERR_NOSUCHCHANNEL(client, channelName));
	}
}

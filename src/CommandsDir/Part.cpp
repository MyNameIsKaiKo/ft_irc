#include "Commands.hpp"
#include "NetworkData.hpp"

void Commands::Part(Client& client, const std::string channelName, const std::string reason) {
		try
		{
			Channel& channel = NETWORK->getChannel(channelName);

			if (!channel.isOnChannel(client))
			{
				ft_send(client.getFd(), ERR_NOTONCHANNEL(client, channel));
				return ;
			}
			channel.sendAll(PARTMSG(client, channel, reason));
			if (channel.isOperator(client))
				channel.removeOperator(client.getFd());
			else
				channel.removeMember(client.getFd());
			if (channel.getConnexions() == 0)
			{
				NETWORK->removeChannel(channel);
				delete &channel;
			}
		}
		catch (const NetworkData::ChannelNotFound& e) {
			ft_send(client.getFd(), ERR_NOSUCHCHANNEL(client, channelName)); }
}

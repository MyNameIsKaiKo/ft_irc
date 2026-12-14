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
		channel.sendAll(KICKMESSAGE(client, kicked, channel, reason));
		if (channel.isOperator(kicked))
			channel.removeOperator(kicked.getFd());
		else
			channel.removeMember(kicked.getFd());
		if (channel.getConnexions() == 0)
		{
			NETWORK->removeChannel(channel);
			delete &channel;
		}
	}
	catch (const NetworkData::ChannelNotFound& e) {
		ft_send(client.getFd(), ERR_NOSUCHCHANNEL(client, channelName)); }
	catch (const NetworkData::ClientNotFound& e) {
		ft_send(client.getFd(), ERR_NOSUCHNICK(client, nickname)); }

}

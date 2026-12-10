#include "Commands.hpp"
#include "NetworkData.hpp"

void Commands::Invite(Client &client, const std::string& nickname, const std::string& channelName) {
	try
	{
		Channel& channel = NETWORK->getChannel(channelName);
		Client& invited = NETWORK->getClient(nickname);

		if (!channel.isOnChannel(client))
		{
			ft_send(client.getFd(), ERR_NOTONCHANNEL(client, channel));
			return ;
		}
		if (channel.isOnChannel(invited))
		{
			ft_send(client.getFd(), ERR_USERONCHANNEL(client, invited, channel));
			return ;
		}
		ft_send(invited.getFd(), RPL_INVITING(client, invited, channel));
		channel.addInvite(&invited);
	}
	catch (const NetworkData::ChannelNotFound& e) {
		ft_send(client.getFd(), ERR_NOSUCHCHANNEL(client, channelName)); }
	catch (const NetworkData::ClientNotFound& e) {
		ft_send(client.getFd(), ERR_NOSUCHNICK(client, channelName)); }		
}
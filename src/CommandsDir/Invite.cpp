#include "Commands.hpp"
#include "NetworkData.hpp"

void Commands::Invite(Client &client, const std::string channelName, const std::string nickname) {
	if (nickname.empty() && channelName.empty())
	{
		std::map<std::string, Channel&>::iterator it = NETWORK->getChannels().begin();
		for (; it != NETWORK->getChannels().end(); it++)
		{
			if (it->second.checkList(&client))
				ft_send(client.getFd(), RPL_INVITELIST(client, it->second));
		}
		ft_send(client.getFd(), RPL_ENDOFINVITELIST(client));
	}
	else
	{
		try
		{
			Channel& channel = NETWORK->getChannel(channelName);
			Client& invited = NETWORK->getClient(nickname);

			if (!channel.isOnChannel(client))
			{
				ft_send(client.getFd(), ERR_NOTONCHANNEL(client, channel));
				return ;
			}
			if (!channel.isOperator(client))
			{
				ft_send(client.getFd(), ERR_CHANOPRIVSNEEDED(client, channel));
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
}
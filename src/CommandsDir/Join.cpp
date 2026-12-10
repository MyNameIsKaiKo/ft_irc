#include "../../includes/Commands.hpp"
#include "../../includes/NetworkData.hpp"
#include "Channel.hpp"

void joinChannel(Client& client, Channel& channel)
{
	std::string list;

	if (channel.getInviteStatus() && channel.checkList(&client))
		channel.removeInvite(&client);
	for (std::map<int, Client&>::iterator it = channel.getOperators().begin(); it != channel.getOperators().end(); it++)
		ft_send(it->second.getFd(), JOINMSG(client, channel));
	for (std::map<int, Client&>::iterator it = channel.getMembers().begin(); it != channel.getMembers().end(); it++)
		ft_send(it->second.getFd(), JOINMSG(client, channel));
	if (!channel.getTopic().empty())
		ft_send(client.getFd(), RPL_TOPIC(client, channel));
	else
		ft_send(client.getFd(), RPL_NOTOPIC(client, channel));
	for (std::map<int, Client&>::iterator it = channel.getOperators().begin(); it != channel.getOperators().end(); it++)
		list += ((it == channel.getOperators().begin()) ? ("@" + it->second.getNickname()) : (" @" + it->second.getNickname()));
	for (std::map<int, Client&>::iterator it = channel.getMembers().begin(); it != channel.getMembers().end(); it++)
		list += ((it == channel.getOperators().begin()) ? it->second.getNickname() : (" " + it->second.getNickname()));
	list += "\r\n";
	ft_send(client.getFd(), RPL_NAMREPLY(client, channel) + list);
	ft_send(client.getFd(), RPL_ENDOFNAMES(client, channel));
}

void	Commands::Join(Client &client, const std::string channelName, const std::string password) {
	std::map<std::string, Channel&>::iterator it = NETWORK->getChannels().find(channelName);
	if (it == NETWORK->getChannels().end())
	{
		Channel *newChannel = new Channel(channelName, client);
		NETWORK->addChannel(*newChannel);
	}
	else if (it->second.getSize() == it->second.getConnexions())
		ft_send(client.getFd(), ERR_CHANNELISFULL(client, it->second));
	else if (it->second.getInviteStatus() && !it->second.checkList(&client))
		ft_send(client.getFd(), ERR_INVITEONLYCHAN(client, it->second));
	else if (it->second.getPasswordStatus() && it->second.getPassword() != password)
		ft_send(client.getFd(), ERR_BADCHANNELKEY(client, it->second));
	else
	{
		it->second.addMember(client);
		joinChannel(client, it->second);
	}
}

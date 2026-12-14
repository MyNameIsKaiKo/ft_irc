#include "Commands.hpp"
#include "NetworkData.hpp"

static void	inviteOnly(Client& client, Channel& channel, const std::string mode)
{
	if ((!channel.getInviteStatus() && mode[0] == '-')
		||(channel.getInviteStatus() && mode[0] == '+'))
		return;
	channel.changeInviteStatus();
	channel.sendAll(CHANGEMODE(client, channel, mode));
}

static void	restricTopic(Client& client, Channel& channel, const std::string mode)
{
	if ((!channel.getTopicStatus() && mode[0] == '-')
		||(channel.getTopicStatus() && mode[0] == '+'))
		return;
	channel.changeTopicStatus();
	channel.sendAll(CHANGEMODE(client, channel, mode));
}

static void	channelKey(Client& client, Channel& channel, const std::string mode, std::string arg)
{
	if (arg.empty())
	{
		ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "MODE"));
		return;
	}
	if (!channel.getPasswordStatus() && mode[0] == '-')
		return;
	if (channel.getPasswordStatus())
	{
		if (mode[0] == '-')
		{
			channel.sendAll(CHANGEMODE(client, channel, mode));
			return;
		}
		channel.sendAll(CHANGEMODEARG(client, channel, mode, arg));
		channel.setPassword(arg);
		return;
	}
	channel.changePasswordStatus();
	channel.setPassword(arg);
	channel.sendAll(CHANGEMODEARG(client, channel, mode, arg));
}

static bool	isOperator(const std::string search, std::map<std::string, Channel&>::iterator itchannel)
{
	std::map<int, Client&>::iterator it = itchannel->second.getOperators().begin();
	for (; it != itchannel->second.getOperators().end(); it++)
	{
		if (search == it->second.getNickname())
			break;
	}
	if (search != it->second.getNickname())
		return false;
	return true;
}

static std::map<int, Client&>::iterator	whichClient(const std::string search, std::map<int, Client&>::iterator start, std::map<int, Client&>::iterator end)
{
	std::map<int, Client&>::iterator it = start;
	for (; it != end; it++)
	{
		if (search == it->second.getNickname())
			break;
	}
	return it;
}

static void	opPrivilege(Client& client, std::map<std::string, Channel&>::iterator it, const std::string mode, std::string arg)
{
	if (arg.empty())
	{
		ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "MODE"));
		return;
	}
	Channel& channel = it->second;
	std::map<int, Client&>::iterator itclient = whichClient(arg, channel.getOperators().begin(), channel.getOperators().end());
	if (isOperator(arg, it) && mode[0] == '-')
	{
		if (channel.getOperators().size() == 1)
			ft_send(client.getFd(), LASTOPERATOR(client));
		channel.sendAll(CHANGEMODEARG(client, channel, mode, arg));
		channel.removeOperator(itclient->first);
		channel.addMember(itclient->second);
	}
	else if (!isOperator(arg, it) && mode[0] == '+')
	{
		channel.addOperator(itclient->second);
		channel.sendAll(CHANGEMODEARG(client, channel, mode, arg));
	}
}

static void	limitMembers(Client& client, Channel& channel, const std::string mode, std::string arg)
{
	if (arg.empty())
	{
		ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "MODE"));
		return;
	}
	if (mode[0] == '-')
	{
		if (channel.getSize() != INT_MAX)
			channel.sendAll(CHANGEMODE(client, channel, mode));
		channel.setSize(INT_MAX);
		return;
	}
	for (int i = 0; arg[i]; i++)
	{
		if (arg[0] == '+')
			continue;
		if (!isdigit(arg[0]))
		{
			ft_send(client.getFd(), ERR_INVALIDMODEPARAM(client, channel, mode, arg, "Limit size must be only numeric"));
			return;
		}
	}
	int newsize = std::atoi(arg.c_str());
	channel.setSize(newsize);
	channel.sendAll(CHANGEMODEARG(client, channel, mode, arg));
}

/* @todo parse arg */
void	Commands::Mode(Client &client, const std::string channelName, const std::string mode, const std::string arg) {
	std::map<std::string, Channel&>::iterator it = NETWORK->getChannels().begin();
	for (; it != NETWORK->getChannels().end(); it++)
	{
		if (it->first == channelName)
			break;
	}
	if (it->first != channelName)
	{
		ft_send(client.getFd(), ERR_NOSUCHCHANNEL(client, channelName));
		return;
	}
	if (!isOperator(client.getNickname(), it))
	{
		ft_send(client.getFd(), ERR_CHANOPRIVSNEEDED(client, it->second));
		return;
	}
	if (mode[0] != '-' && mode[0] != '+')
	{
		ft_send(client.getFd(), ERR_UNKNOWNMODE(client, mode[0]));
		return;
	}
	char	cmd[NB_MODE] = {'i', 't', 'k', 'o', 'l'};
	int		i = 0;

	for (; i < NB_MODE && mode[1] != cmd[i]; i++)
		;
	switch (i) {
		case 0:
			inviteOnly(client, it->second, mode);
			break;
		case 1:
			restricTopic(client, it->second, mode);
			break;
		case 2:
			channelKey(client, it->second, mode, arg);
			break;
		case 3:
			opPrivilege(client, it, mode, arg);
			break;
		case 4:
			limitMembers(client, it->second, mode, arg);
			break;
		default :
			ft_send(client.getFd(), ERR_UMODEUNKNOWNFLAG(client));
	}
}

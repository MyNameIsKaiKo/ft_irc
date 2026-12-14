#include "Commands.hpp"
#include "NetworkData.hpp"

static void	inviteOnly(Client& client, std::map<std::string, Channel&>::iterator it, const std::string mode)
{
	if ((!it->second.getInviteStatus() && mode[0] == '-')
		||(it->second.getInviteStatus() && mode[0] == '+'))
		return;
	it->second.changeInviteStatus();
	it->second.sendAll(CHANGEMODE(client, it->second.getName(), mode));
}

static void	restricTopic(Client& client, std::map<std::string, Channel&>::iterator it, const std::string mode)
{
	if ((!it->second.getTopicStatus() && mode[0] == '-')
		||(it->second.getTopicStatus() && mode[0] == '+'))
		return;
	it->second.changeTopicStatus();
	it->second.sendAll(CHANGEMODE(client, it->second.getName(), mode));
}

static void	channelKey(Client& client, std::map<std::string, Channel&>::iterator it, const std::string mode, std::string arg)
{
	if (arg.empty())
	{
		ft_send(client.getFd(), ERR_NEEDMOREPARAMS(client, "MODE"));
		return;
	}
	if (!it->second.getPasswordStatus() && mode[0] == '-')
		return;
	if (it->second.getPasswordStatus())
	{
		if (mode[0] == '-')
		{
			it->second.sendAll(CHANGEMODE(client, it->second.getName(), mode));
			return;
		}
		it->second.sendAll(CHANGEMODEARG(client, it->second.getName(), mode, arg));
		it->second.setPassword(arg);
		return;
	}
	it->second.changePasswordStatus();
	it->second.setPassword(arg);
	it->second.sendAll(CHANGEMODEARG(client, it->second.getName(), mode, arg));
}

static bool	isOperator(const std::string search, std::map<std::string, Channel&>::iterator channel)
{
	std::map<int, Client&>::iterator it = channel->second.getOperators().begin();
	for (; it != channel->second.getOperators().end(); it++)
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
	std::map<int, Client&>::iterator itclient = whichClient(arg, it->second.getOperators().begin(), it->second.getOperators().end());
	if (isOperator(arg, it) && mode[0] == '-')
	{
		if (it->second.getOperators().size() == 1)
			ft_send(client.getFd(), LASTOPERATOR(client));
		it->second.sendAll(CHANGEMODEARG(client, it->second.getName(), mode, arg));
		it->second.removeOperator(itclient->first);
		it->second.addMember(itclient->second);
	}
	else if (!isOperator(arg, it) && mode[0] == '+')
	{
		it->second.addOperator(itclient->second);
		it->second.sendAll(CHANGEMODEARG(client, it->second.getName(), mode, arg));
	}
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
			inviteOnly(client, it, mode);
			break;
		case 1:
			restricTopic(client, it, mode);
			break;
		case 2:
			channelKey(client, it, mode, arg);
			break;
		case 3:
			opPrivilege(client, it, mode, arg);
			break;
		case 4:
		{
			std::cout << "mode:" << mode << std::endl;
			//add limit nb people in channel /!\ ne peux pas etre inf au nb d'user deja dedans
			//rename size -> limit
			//connextion nb actuel
			break;
		}
		default :
			ft_send(client.getFd(), ERR_UMODEUNKNOWNFLAG(client));
	}
}

#include "Commands.hpp"
#include "NetworkData.hpp"

static void	inviteOnly(std::map<std::string, Channel&>::iterator it, const std::string mode, std::string arg)
{
	if (!arg.empty())
	{
		std::cout << "l'arg doit etre empty" << std::endl;
		return;
	}
	if ((!it->second.getInviteStatus() && mode[0] == '-')
		||(it->second.getInviteStatus() && mode[0] == '+'))
		return;
	it->second.changeInviteStatus();
}

static void	restricTopic(std::map<std::string, Channel&>::iterator it, const std::string mode, std::string arg)
{
	if (!arg.empty())
	{
		std::cout << "l'arg doit etre empty" << std::endl;
		return;
	}
	if ((!it->second.getTopicStatus() && mode[0] == '-')
		||(it->second.getTopicStatus() && mode[0] == '+'))
		return;
	it->second.changeTopicStatus();
}

static void	channelKey(Client& client, std::map<std::string, Channel&>::iterator it, const std::string mode, std::string arg)
{
	if (arg.empty())
	{
		ft_send(client.getFd(), ERR_INVALIDKEY(client));
		return;
	}
	if ((!it->second.getPasswordStatus() && mode[0] == '-'))
		return; // ERR_INVALIDKEY (525) ?
	if ((it->second.getPasswordStatus() && mode[0] == '+'))
	{
		std::cout << "change mdp" << std::endl; //ça peut etre cool de l'envoyer aux gens sur le serv
		it->second.setPassword(arg);
		return;
	}
	std::cout << "state Password before: " << it->second.getPasswordStatus() << std::endl;
	it->second.changePasswordStatus();
	it->second.setPassword(arg);
	std::cout << "state Password after:" << it->second.getPasswordStatus() << std::endl;
	std::cout << "new Password:" << it->second.getPassword() << std::endl;
}

static bool	isOperator(const std::string search, std::map<std::string, Channel&>::iterator channel)
{
	std::map<int, Client&>::iterator it = channel->second.getOperators().begin();
	for (; it != channel->second.getOperators().end(); it++)
	{
		if (search == it->second.getNickname())
			break;
	}
	if (search == it->second.getNickname())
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

static void	opPrivilege(std::map<std::string, Channel&>::iterator it, const std::string mode, std::string arg)
{
	if (arg.empty())
	{
		std::cout << "warning l'arg est empty" << std::endl;
		return;
	}
	if (isOperator(arg, it))
	{
		std::map<int, Client&>::iterator itclient = whichClient(arg, it->second.getOperators().begin(), it->second.getOperators().end());
		if (mode[0] == '-')
		{
			it->second.removeOperator(itclient->first);
			if (it->second.getMembers().size() == 0)
				std::cout << "warning les modes mis en places sur le channel resterons en l'etat. Il n'y aura plus d'administrateur sur ce channel" << std::endl;
			else
				std::cout << arg << "n'est plus op" << std::endl;
		}
		else if (mode[0] == '+')
			std::cout << arg << "est deja operator" << std::endl;
		return;
	}
	std::map<int, Client&>::iterator itclient = whichClient(arg, it->second.getMembers().begin(), it->second.getMembers().end());
	if (itclient == it->second.getMembers().end())
	{
		std::cout << "la personne que tu veux ajouter n'est pas membre" << std::endl;
		return;
	}
	if (mode[0] == '+')
	{
		it->second.addOperator(itclient->second);
		std::cout << arg << "est mtn op" << std::endl;
	}
	else if (mode[0] == '-')
		std::cout << arg << "n'est pas operateur" << std::endl;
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
			inviteOnly(it, mode, arg);
			break;
		case 1:
			restricTopic(it, mode, arg);
			break;
		case 2:
			channelKey(client, it, mode, arg);
			break;
		case 3:
			opPrivilege(it, mode, arg);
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

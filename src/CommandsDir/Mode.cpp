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
	std::cout << "state Topic before: " << it->second.getTopicStatus() << std::endl;
	it->second.changeTopicStatus();
	std::cout << "state Topic after:" << it->second.getTopicStatus() << std::endl;
}

static void	channelKey(std::map<std::string, Channel&>::iterator it, const std::string mode, std::string arg)
{
	if (arg.empty())
	{
		std::cout << "warning l'arg est empty" << std::endl;
		return;
	}
	if ((!it->second.getPasswordStatus() && mode[0] == '-'))
		return;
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
	std::cout << "Password:" << it->second.getPassword() << std::endl;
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

static std::map<int, Client&>::iterator	isMember(const std::string search, std::map<std::string, Channel&>::iterator channel)
{
	std::map<int, Client&>::iterator it = channel->second.getMembers().begin();
	for (; it != channel->second.getMembers().end(); it++)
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
		if (mode[0] == '-')
		{
			if (it->second.getMembers().size() == 1)
				//faire un avertissement, il n'y aura plus d'op pour changer les modes mis en place
				//mettre un boolean
		}

	}


	if (mode[0] == '+')
	{
		std::map<int, Client&>::iterator itclient = isMember(arg, it);
		if (isOperator(arg, it))
			std::cout << arg << " est deja op" << std::endl;
		else if (itclient == it->second.getMembers().end())
			std::cout << "la personne que tu veux ajouter n'est pas membre" << std::endl;
		else
			it->second.addOperator(itclient->second);
		return;
	}
}

//parse arg
static void	excecuteMode(Client &client,
	std::map<std::string, Channel&>::iterator it, const std::string mode, std::string arg)
{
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
			channelKey(it, mode, arg);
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
			std::cout << "j'ai pas trouvé le mode, il faut un msg d'erreur" << std::endl;
	}
}

void	Commands::Mode(Client &client, const std::string channelName, const std::string mode, const std::string arg) {
	std::map<std::string, Channel&>::iterator it = NETWORK->getChannels().begin();
	for (; it != NETWORK->getChannels().end(); it++)
	{
		if (it->first == channelName)
			break;
	}
	if (it->first != channelName)
	{
		std::cout << "not found channel" << std::endl;
		return;
	}
	if (!isOperator(client.getNickname(), it))
	{
		std::cout << "tu n'es pas operateur" << std::endl;
		return;
	}
	if (mode[0] != '-' && mode[0] != '+')
	{
		std::cout << "pas le bon arg devant le mode, il faut un msg d'erreur" << std::endl;
		return;
	}
	excecuteMode(client, it, mode, arg);
}

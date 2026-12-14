#include "Commands.hpp"
#include "NetworkData.hpp"


//possible de rassembler avec une string empty
// static void	excecuteMode(std::map<std::string, Channel&>::iterator it, const std::string mode)
// {
// 	char	cmd[NB_MODE] = {'i', 't'};
// 	int		i = 0;
// 	for (; i < NB_MODE && mode[1] != cmd[i]; i++)
// 		;
// 	switch (i) {
// 		case 0:
// 		{
// 			if ((!it->second.getInviteStatus() && mode[0] == '-')
// 				||(it->second.getInviteStatus() && mode[0] == '+'))
// 				break;
// 			std::cout << "state Invite before: " << it->second.getInviteStatus() << std::endl;
// 			it->second.changeInviteStatus();
// 			std::cout << "state Invite after:" << it->second.getInviteStatus() << std::endl;
// 			break;
// 		}
// 		case 1:
// 		{
// 			if ((!it->second.getTopicStatus() && mode[0] == '-')
// 				||(it->second.getTopicStatus() && mode[0] == '+'))
// 				break;
// 			std::cout << "state Topic before: " << it->second.getTopicStatus() << std::endl;
// 			it->second.changeTopicStatus();
// 			std::cout << "state Topic after:" << it->second.getTopicStatus() << std::endl;
// 			break;
// 		}
// 		default :
// 			std::cout << "j'ai pas trouvé le mode, il faut un msg d'erreur" << std::endl;
// 	}
// }

// void	Commands::Mode(const std::string channelName, const std::string mode) {
// 	std::map<std::string, Channel&>::iterator it = NETWORK->getChannels().begin();
// 	for (; it != NETWORK->getChannels().end(); it++)
// 	{
// 		if (it->first == channelName)
// 			break;
// 	}
// 	if (it->first != channelName)
// 	{
// 		std::cout << "not found channel" << std::endl;
// 		return;
// 	}
// 	if (mode[0] != '-' && mode[0] != '+')
// 	{
// 		std::cout << "pas le bon arg devant le mode, il faut un msg d'erreur" << std::endl;
// 		return;
// 	}
// 	excecuteMode(it, mode);
// }

//parse arg
static void	excecuteMode(std::map<std::string, Channel&>::iterator it, const std::string mode, std::string arg)
{
	char	cmd[NB_MODE_ARG] = {'k', 'o', 'l'};
	int		i = 0;
	for (; i < NB_MODE_ARG && mode[1] != cmd[i]; i++)
		;
	switch (i) {
		case 0:
		{
			if ((!it->second.getPasswordStatus() && mode[0] == '-'))
				break;
			if ((it->second.getPasswordStatus() && mode[0] == '+'))
			{
				std::cout << "change mdp" << std::endl;
				it->second.setPassword(arg);
				break;
			}
			std::cout << "state Password before: " << it->second.getPasswordStatus() << std::endl;
			it->second.changePasswordStatus();
			it->second.setPassword(arg);
			std::cout << "state Password after:" << it->second.getPasswordStatus() << std::endl;
			std::cout << "Password:" << it->second.getPassword() << std::endl;
			break;
		}
		case 1:
		{
			std::cout << "mode:" << mode << std::endl;
			//add in op list
			break;
		}
		case 2:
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

void	Commands::Mode(const std::string channelName, const std::string mode, const std::string arg) {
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
	if (mode[0] != '-' && mode[0] != '+')
	{
		std::cout << "pas le bon arg devant le mode, il faut un msg d'erreur" << std::endl;
		return;
	}
	excecuteMode(it, mode, arg);
}

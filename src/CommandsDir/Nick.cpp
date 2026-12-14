#include "../../includes/Commands.hpp"
#include "NetworkData.hpp"

static bool	validChar(Client& client,const std::string str)
{
	for (size_t i = 0; i < str.length(); i++)
	{
		if (!(isalnum(str[i]) || str[i] == '[' || str[i] == ']'
			|| str[i] == '{' || str[i] == '}' || str[i] == '|' || str[i] == '\\'))
			{
				ft_send(client.getFd(), ERR_ERRONEUSNICKNAME(client));
				return false;
			}
	}
	return true;
}

static bool	availableNickname(Client& client, const std::string nickname) //focntionne pas
{
	std::map<int, Client&>::iterator	tit = NETWORK->getClients().find(5);
	std::cout << "test avec fd en brut: " << tit->first << " " << tit->second.getNickname() << std::endl;
	std::map<int, Client&>::iterator	it = NETWORK->getClients().begin();
	for (; it != NETWORK->getClients().end(); it++)
	{
		std::cout << "check double nickname: " << it->first << " " << it->second.getNickname() << std::endl;
		if (client.getFd() != it->second.getFd() && nickname == it->second.getNickname())
		{
			ft_send(client.getFd(), ERR_NICKNAMEINUSE(client));
			return false;
		}
	}
	return true;
}

void	Commands::Nick(Client& client, const std::string nickname) {
	if (!client.getStatePasswrd())
	{
		ft_send(client.getFd(), ERR_NOTREGISTERED(client));
		return;
	}
	if (nickname.empty()) //impossible
	{
		ft_send(client.getFd(), ERR_NONICKNAMEGIVEN);
		return;
	}
	if (!validChar(client, nickname) || !availableNickname(client, nickname))
		return;
	std::string	lastNickname = client.getNickname();
	client.setNickname(nickname);

	std::map<int, Client&>::iterator	tit = NETWORK->getClients().find(client.getFd());
	std::cout << client.getNickname() << " in network " << tit->second.getNickname() << std::endl;
	std::map<int, Client&>::iterator	it = NETWORK->getClients().begin();
	for (; it != NETWORK->getClients().end(); it++)
	{
		ft_send(it->first, SETNICKNAME(client, lastNickname)); /* @warning I send everyone but only people in the same channel should receive it*/
	}
	if (client.getUsername().empty())
	{
		client.setUsername(nickname);
		client.setRealname(nickname);
		ft_send(client.getFd(), DEFAULTREALUSERNAME);
	}
	if (!client.getIsConnected())
	{
		client.setIsConnected(true);
		ft_send(client.getFd(), RPL_WELCOME);
	}
}

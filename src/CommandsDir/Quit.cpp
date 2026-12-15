#include "Commands.hpp"
#include "NetworkData.hpp"

void Commands::Quit(Client& client, const std::string reason) {
	std::map<std::string, Channel&>::iterator it = NETWORK->getChannels().begin();
	for(; it != NETWORK->getChannels().end(); it++)
	{
		it->second.sendAll(QUITMSG(client, reason));
		if (it->second.checkList(&client))
			it->second.removeInvite(&client);
		if (!it->second.isOnChannel(client))
			continue;
		if (it->second.isOperator(client))
			it->second.removeOperator(client.getFd());
		else
			it->second.removeMember(client.getFd());
	}
	NETWORK->removeClient(client);
	close(client.getFd());
	delete &client;
}
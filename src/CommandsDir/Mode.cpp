#include "Commands.hpp"
#include "NetworkData.hpp"

void	Commands::Mode(Channel &channel, const std::string mode) {
	//est ce que channel existe ?
	// std::map<std::string, Channel&>::iterator it = NETWORK->getChannels().find(channel.getName());
	// for (; it != NETWORK->getChannels().end(); it++)
	// 	;
	// if (it != NETWORK->getChannels().end())
	// 	std::cout << "not found channel" << std::endl;
	// (void) mode;


	// if (mode.size() != 2)
		// err_mode
	(void)channel;
	(void)mode;
}

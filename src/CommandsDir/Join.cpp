#include "../../includes/Commands.hpp"
#include "../../includes/NetworkData.hpp"
#include "Channel.hpp"

void joinChannel(Client& client, Channel& channel)
{
	std::string list;

	if (channel.getInviteStatus() && channel.checkList(&client))
		channel.removeInvite(&client);
	for (std::map<int, Client&>::iterator it = channel.getOperators().begin(); it != channel.getOperators().end(); it++)
		std::cout << JOINMSG(client, channel);//ft_send(it->second.getFd(), JOINMSG(client, channel));
	for (std::map<int, Client&>::iterator it = channel.getMembers().begin(); it != channel.getMembers().end(); it++)
		std::cout << JOINMSG(client, channel);//ft_send(it->second.getFd(), JOINMSG(client, channel));
	if (channel.getIsTopic())
		std::cout << RPL_TOPIC(client, channel);//ft_send(client.getFd(), RPL_TOPIC(client, channel));
	else
		std::cout << RPL_NOTOPIC(client, channel);//ft_send(client.getFd(), RPL_NOTOPIC(client, channel));
	for (std::map<int, Client&>::iterator it = channel.getOperators().begin(); it != channel.getOperators().end(); it++)
		list += ((it == channel.getOperators().begin()) ? ("@" + it->second.getNickname()) : (" @" + it->second.getNickname()));
	for (std::map<int, Client&>::iterator it = channel.getMembers().begin(); it != channel.getMembers().end(); it++)
		list += ((it == channel.getOperators().begin()) ? it->second.getNickname() : (" " + it->second.getNickname()));
	list += "\r\n";
	std::cout << RPL_NAMREPLY(client, channel) + list;//ft_send(client.getFd(), RPL_NAMREPLY(client, channel) + list);
	std::cout << RPL_ENDOFNAMES(client, channel);//ft_send(client.getFd(), RPL_ENDOFNAMES(client, channel));
}

void	Commands::Join(Client &client, const std::string channelName, const std::string password) {
	std::map<std::string, Channel&>::iterator it = NETWORK->getChannels().find(channelName);
	if (it == NETWORK->getChannels().end())
	{
		Channel newChannel(channelName, client);
		NETWORK->addChannel(newChannel);
		joinChannel(client, newChannel);
	}
	else if (it->second.getSize() == it->second.getConnexions())
		std::cout << ERR_CHANNELISFULL(client, it->second);//ft_send(client.getFd(), ERR_CHANNELISFULL(client, it->second));
	else if (it->second.getInviteStatus() && !it->second.checkList(&client))
		std::cout << ERR_INVITEONLYCHAN(client, it->second);//ft_send(client.getFd(), ERR_INVITEONLYCHAN(client, it->second));
	else if (it->second.getPasswordStatus() && it->second.getPassword() != password)
		std::cout << ERR_BADCHANNELKEY(client, it->second);//ft_send(client.getFd(), ERR_BADCHANNELKEY(client, it->second));
	else
	{
		it->second.addMember(client);
		joinChannel(client, it->second);
	}
}

// int main()
// {
// 	NETWORK->setPort(8080);
// 	NETWORK->setPassword("password");

// 	try { NETWORK->init(); }
// 	catch(const std::exception& e)
// 	{
// 		std::cout << e.what() << std::endl;
// 		return 1;
// 	}

// 	Client client(1);
// 	std::string nick1 = "Nabil";
// 	std::string user1 = "RNabil";
// 	std::string real1 = "R_nabil";
// 	Client client2(2);
// 	std::string nick2 = "Rachou";
// 	std::string user2 = "LRachou";
// 	std::string real2 = "L_rachou";
// 	Client client3(3);
// 	std::string nick3 = "Lisa";
// 	std::string user3 = "DLisa";
// 	std::string real3 = "D_lisa";

// 	client.setNickname(nick1);
// 	client.setUsername(user1);
// 	client.setRealname(real1);

// 	std::cout << "client 1: " << client.getNickname() + " - " + client.getUsername() + " - " + client.getRealname() << std::endl;

// 	client2.setNickname(nick2);
// 	client2.setUsername(user2);
// 	client2.setRealname(real2);

// 	std::cout << "client 2: " << client2.getNickname() + " - " + client2.getUsername() + " - " + client2.getRealname() << std::endl;

// 	client3.setNickname(nick3);
// 	client3.setUsername(user3);
// 	client3.setRealname(real3);

// 	std::cout << "client 3: " << client3.getNickname() + " - " + client3.getUsername() + " - " + client3.getRealname() << std::endl;

// 	NETWORK->addClient(client);
// 	NETWORK->addClient(client2);
// 	NETWORK->addClient(client3);
// 	Channel *test = new Channel("test", client);
// 	// test->setSize(2);
// 	// test->changeInviteStatus();
// 	// test->changePasswordStatus();
// 	// std::string pass = "pass";
// 	// test->setPassword(pass);
// 	// test->changeIsTopic();
// 	// std::string topic = "this is the best topic ever";
// 	// test->setTopic(topic);
// 	NETWORK->addChannel(*test);

// 	std::cout << "connexions: " << test->getConnexions() << std::endl;
// 	std::cout << "-----------------------------------" << std::endl;
// 	Commands::Join(client2, "test", "pass");
// 	std::cout << "connexions: " << test->getConnexions() << std::endl;
// 	std::cout << "-----------------------------------" << std::endl;
// 	Commands::Join(client3, "test", "invalid");
// 	std::cout << "connexions: " << test->getConnexions() << std::endl;
// 	std::cout << "-----------------------------------" << std::endl;

// 	test->printop();
// 	delete test;
// }
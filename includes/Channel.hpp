#pragma once

#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <limits.h>
#include "Client.hpp"
#include "Commands.hpp"

class	NetworkData;

class Channel
{
	private:
		unsigned int			_connexions;//nbr of users actually connected
		unsigned int			_size;//max size of a channel (+l)
		bool					_inviteStatus;//if the channel is on invite only mode (+i)
		bool					_topicStatus;//if the topic is restricted to operators or not (+t)
		bool					_passwordStatus;//if the channel is restricted by a password (+k)
		bool					_singleOperator;//s'il n'y a plus qu'un seul operator qui veut ne plus l'etre (peut etre le rattacher au client aussi) => si ca a deja etait dis pour lui, sur ce channel
		std::string 			_name;
		std::string				_topic;//name of the topic
		std::string				_password;//password of the channel (+k)
		std::map<int, Client&>	_members;
		std::map<int, Client&>	_operators;
		std::vector<Client*>	_invitList;
	public:
		Channel();
		Channel(const std::string& name, Client &operators);
		~Channel();

		class UserNotInChannel: public std::exception {public: const char* what() const throw();};

		void addMember(Client& members);
		void addOperator(Client& operators);
		void removeMember(const int fd);
		void removeOperator(const int fd);

		std::map<int, Client&>& getMembers();
		std::map<int, Client&>& getOperators();
		std::string& getName(void);
		std::string& getTopic(void);
		std::string& getPassword(void);
		unsigned int getConnexions(void) const;
		unsigned int getSize(void) const;
		bool getInviteStatus(void) const;
		bool getTopicStatus(void) const;
		bool getPasswordStatus(void) const;

		void setSize(const int size);
		void setTopic(std::string& newTopic);
		void setPassword(std::string& newPass);
		void changeInviteStatus();
		void changeTopicStatus();
		void changePasswordStatus();

		bool isOnChannel(Client& client);
		bool isOperator(Client& client);

		bool checkList(const Client* client);//check if a client is on the invitList (on invite only mode +i)
		void addInvite(Client* invited);//add a client to the invite list
		void removeInvite(const Client* invited);//remove a client from the invite list (when this client join the channel)

		void printop(void);//for debug, remove later
};

void	joinChannel(Client& client, Channel& channel);
void	ft_send(const int& fd, const std::string& msg);

#include "Channel.hpp"


Channel::Channel(): _connexions(0), _size(INT_MAX), _inviteStatus(false), _topicStatus(false), _passwordStatus(false), _name("default") {
}

Channel::Channel(const std::string& name, Client &operators): _size(INT_MAX), _inviteStatus(false), _topicStatus(false), _passwordStatus(false), _name(name) {
	_operators.insert(std::make_pair<int, Client&>(operators.getFd(), operators));
	joinChannel(operators, *this);
	_connexions = 1;
}

Channel::~Channel() {
}

const char* Channel::UserNotInChannel::what(void) const throw() { return ("They aren't on that channel"); }

void Channel::addMember(Client& member) {
	_members.insert(std::make_pair<int, Client&>(member.getFd(), member));
	_connexions++;
}

void Channel::addOperator(Client& operators) {
	_operators.insert(std::make_pair<int, Client&>(operators.getFd(), operators));
	_connexions++;
}

/* @todo add msg if fd not found
	@warning add security */
void Channel::removeMember(const int fd) {
	std::map<int, Client&>::iterator it = _members.find(fd);
	if (it == _members.end())
		throw UserNotInChannel();
	_members.erase(it);
	_connexions--;
}

/* @todo add msg if fd not found
	@warning add security */
void Channel::removeOperator(const int fd) {
	std::map<int, Client&>::iterator it = _operators.find(fd);
	_operators.erase(it);
	_connexions--;
}

bool Channel::isOnChannel(Client& client) {
	std::map<int, Client&>::iterator it = getMembers().find(client.getFd());
	std::map<int, Client&>::iterator it2 = getOperators().find(client.getFd());
	if (it == getMembers().end())
	{
		if (it2 == getOperators().end())
			return false;
	}
	return true;
}

bool Channel::isOperator(Client& client)
{
	std::map<int, Client&>::iterator it = getOperators().find(client.getFd());
	if (it == getOperators().end())
		return (false);
	return (true);
}

bool Channel::checkList(const Client* client) {
	for (std::vector<Client*>::iterator it = _invitList.begin(); it != _invitList.end(); it++)
	{
		if (*it == client)
			return true;
	}
	return false;
}

void Channel::addInvite(Client* invited) {
	_invitList.push_back(invited);
}

void Channel::removeInvite(const Client* invited) {
	std::vector<Client*>::iterator it = _invitList.begin();
	while (it != _invitList.end())
	{
		if (*it == invited)
			break;
		it++;
	}
	_invitList.erase(it);
}

std::map<int, Client&>& Channel::getMembers() { return _members; }
std::map<int, Client&>& Channel::getOperators() { return _operators; }
std::string& Channel::getName(void) { return _name; }
unsigned int Channel::getConnexions(void) const { return _connexions; }
unsigned int Channel::getSize(void) const { return _size; }
bool Channel::getInviteStatus(void) const { return _inviteStatus; }
bool Channel::getTopicStatus(void) const { return _topicStatus; }
bool Channel::getPasswordStatus(void) const { return _passwordStatus; }
std::string& Channel::getTopic(void) { return _topic; }
std::string& Channel::getPassword(void) { return _password; }

void Channel::setSize(const int size) { _size = size; }
void Channel::setPassword(std::string& newPass) { _password = newPass; }
void Channel::setTopic(std::string& newTopic) {	_topic = newTopic; }

void Channel::changeInviteStatus() { _inviteStatus = !_inviteStatus; }
void Channel::changeTopicStatus() { _topicStatus = !_topicStatus; }
void Channel::changePasswordStatus() { _passwordStatus = !_passwordStatus; }

void Channel::sendAll(const std::string msg) {
	for (std::map<int, Client&>::iterator it = getOperators().begin(); it != getOperators().end(); it++)
		ft_send(it->second.getFd(), msg);
	for (std::map<int, Client&>::iterator it = getMembers().begin(); it != getMembers().end(); it++)
		ft_send(it->second.getFd(), msg);
}


//for debug, remove later
void	Channel::printop(void) {
	std::cout << "members size: [" << _members.size() << "]" << std::endl;
	std::cout << "active members in Channel [" << getName() << "]" << std::endl;
	for (std::map<int, Client&>::iterator it = _members.begin(); it != _members.end(); it++)
		std::cout << it->second.getNickname() << "'s fd: " << it->second.getFd() << std::endl;
	std::cout << std::endl << "operators size: [" << _operators.size() << "]" << std::endl;
	std::cout << "active operators in Channel [" << getName() << "]" << std::endl;
	for (std::map<int, Client&>::iterator it = _operators.begin(); it != _operators.end(); it++)
		std::cout << it->second.getNickname() << "'s fd: " << it->second.getFd() << std::endl;
}

/*
	@todo join
	@todo send message to all users
	@todo research for channel size (defini par nous ou taille standard?)
	@todo set some reply message for clients
*/

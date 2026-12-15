#include "NetworkData.hpp"

NetworkData* NetworkData::_myself = NULL;

NetworkData::NetworkData(): _port(-1), _password("default"), _listen_fd(-1), _epfd(-1) {
	memset(&_ev, 0, sizeof(_ev));
}

NetworkData::~NetworkData() {
	if (_epfd >= 0)
		close(_epfd);
	if (_listen_fd >= 0)
		close(_listen_fd);
	for (std::map<std::string, Channel&>::iterator it = getChannels().begin(); it != getChannels().end(); it++)
		delete (&it->second);
	for (std::map<int, Client&>::iterator it = getClients().begin(); it != getClients().end(); it++)
	{
		close(it->second.getFd());
		delete (&it->second);
	}
}

NetworkData* NetworkData::getInstance() {
	if (!_myself)
		_myself = new NetworkData;
	return (_myself);
}

void NetworkData::destroyInstance() {
	if (_myself)
		delete _myself;
}

void NetworkData::init() {
	setListenfd(setup_socket());
	bind_socket();
	epoll_setup();
}

const char* NetworkData::SocketFailed::what(void) const throw() { return ("socket() failed"); }
const char* NetworkData::SetsockoptFailed::what(void) const throw() { return ("setsockopt() failed"); }
const char* NetworkData::FcntlFailed::what(void) const throw() { return ("fcntl() failed"); }
const char* NetworkData::BindFailed::what(void) const throw() { return ("bind() failed"); }
const char* NetworkData::ListenFailed::what(void) const throw() { return ("listen() failed"); }
const char* NetworkData::EpollFailed::what(void) const throw() { return ("epoll() failed"); }
const char* NetworkData::EpollCTLFailed::what(void) const throw() { return ("epoll_ctl: event EPOLL_CTL_ADD failed"); }
const char* NetworkData::ChannelNotFound::what(void) const throw() { return ("Channel not found"); }
const char* NetworkData::ClientNotFound::what(void) const throw() { return ("Client not found"); }

int NetworkData::getPort(void) { return(_port); }
std::string& NetworkData::getPassword(void) { return(_password); }
int NetworkData::getListenfd(void) { return(_listen_fd); }
int NetworkData::getEpollfd(void) { return(_epfd); }
std::map<int, Client&>& NetworkData::getClients() { return (_clients); }
std::map<std::string, Channel&>& NetworkData::getChannels() { return (_channels); }

Channel& NetworkData::getChannel(const std::string channel) const {
	std::map<std::string, Channel&>::const_iterator it = _channels.find(channel);
	if (it != _channels.end())
		return (it->second);
	throw NetworkData::ChannelNotFound();
}

Client& NetworkData::getClient(const std::string nickname) const {
	for (std::map<int, Client&>::iterator it = NETWORK->getClients().begin(); it != NETWORK->getClients().end(); it++)
	{
		if (it->second.getNickname() == nickname)
			return it->second;
	}
	throw NetworkData::ClientNotFound();
}

Client& NetworkData::getClient(const int fd) const {
	std::map<int, Client&>::iterator it = NETWORK->getClients().find(fd);
	if (it == NETWORK->getClients().end())
		throw NetworkData::ClientNotFound();
	return it->second;
}

void NetworkData::setPort(const int port) { _port = port; }
void NetworkData::setPassword(const std::string password) { _password = password; }
void NetworkData::setListenfd(const int listen_fd) { _listen_fd = listen_fd; }
void NetworkData::setEpollfd(const int epfd) { _epfd = epfd; }

void NetworkData::addClient(Client& client) {
	_clients.insert(std::make_pair<int, Client&>(client.getFd(), client));
}

void NetworkData::addChannel(Channel& channel) {
	_channels.insert(std::make_pair<std::string, Channel&>(channel.getName(), channel));
}

void NetworkData::removeChannel(Channel& channel) {
	_channels.erase(channel.getName());
}

void NetworkData::removeClient(Client& client) {
	_clients.erase(client.getFd());
}
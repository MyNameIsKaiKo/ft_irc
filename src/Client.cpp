#include "Client.hpp"

Client::Client(int fd) : _fd(fd), _nickname("*"), _password(false), _isConnected(false) {}

Client::~Client() {}

void		Client::appendBuffer(const std::string& data)
{this->_recvBuffer += data;}

//getFunc
int			Client::getFd() const { return _fd; }
std::string	Client::getRealname() const { return _realname; }
std::string	Client::getUsername() const { return _username; }
std::string	Client::getNickname() const { return _nickname; }
std::string	Client::getCmd() const { return _linecmd;}
bool		Client::getStatePasswrd() const { return _password; }
bool		Client::getIsConnected() const { return _isConnected; }
std::string&	Client::getBuffer() {return (this->_recvBuffer);}

//setFunc
void	Client::setRealname(const std::string realname) { _realname = realname; }
void	Client::setUsername(const std::string username) { _username = username; }
void	Client::setNickname(const std::string nickname) { _nickname = nickname; }
void	Client::setCmd(const std::string cmd) { _linecmd = cmd; }
void	Client::setStatePasswrd(bool val) { _password = val; }
void	Client::setIsConnected(bool val) { _isConnected = val; }

bool	Client::operator==(const Client& other) const {
	if (this == &other)
		return true;
	return false;
}

bool	Client::operator!=(const Client& other) const {
	if (this == &other)
		return false;
	return true;
}
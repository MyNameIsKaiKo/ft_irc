/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nredouan <nredouan@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 20:12:16 by ldepenne          #+#    #+#             */
/*   Updated: 2026/12/07 20:23:33 by nredouan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"

Client::Client(int fd) : _fd(fd), _nickname("*"), _password(false), _isRegister(false) {}

Client::~Client() {}

//getFunc
int				Client::getFd() const { return _fd; }
std::string&	Client::getRealname() { return _realname; }
std::string&	Client::getUsername() { return _username; }
std::string&	Client::getNickname() { return _nickname; }
std::string&	Client::getCmd() { return _linecmd;}
bool			Client::getStatePasswrd() const { return _password; }
bool			Client::getIsRegister() const { return _isRegister; }

//setFunc
void	Client::setRealname(std::string& realname) { _realname = realname; }
void	Client::setUsername(std::string& username) { _username = username; }
void	Client::setNickname(std::string& nickname) { _nickname = nickname; }
void	Client::setCmd(std::string& cmd) { _linecmd = cmd; }
void	Client::setStatePasswrd(bool val) { _password = val; }
void	Client::setIsRegister(bool val) { _isRegister = val; }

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
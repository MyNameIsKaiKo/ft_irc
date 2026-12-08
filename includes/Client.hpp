/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nredouan <nredouan@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 20:13:17 by ldepenne          #+#    #+#             */
/*   Updated: 2026/12/07 20:23:56 by nredouan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

# include <iostream>
# include "defines_msg.hpp"

class	Client {
	public:
		Client(int fd);
		~Client();

		//getFunc
		int				getFd() const;
		std::string&	getRealname();
		std::string&	getUsername();
		std::string&	getNickname();
		std::string&	getCmd();
		bool			getStatePasswrd() const;
		bool			getIsRegister() const;

		//setFunc
		void		setRealname(std::string& newNick);
		void		setUsername(std::string& newNick);
		void		setNickname(std::string& newNick);
		void		setCmd(std::string& cmd);
		void		setStatePasswrd(bool val);
		void		setIsRegister(bool val);

		bool		operator==(const Client& other) const;
		bool		operator!=(const Client& other) const;

	private:
		int			_fd;
		std::string	_realname;
		std::string	_username;
		std::string	_nickname; //doit etre unique + voir regle
		std::string	_linecmd;
		bool		_password;
		bool		_isRegister;
};

#endif

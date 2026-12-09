/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Commands.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ldepenne <ldepenne@student.42angouleme.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 19:58:42 by ldepenne          #+#    #+#             */
/*   Updated: 2026/12/08 14:59:15 by ldepenne         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMMANDS_HPP
# define COMMANDS_HPP

# include <iostream>
# include "Client.hpp"
# include <sys/socket.h>
# include <cstring>

# define SERVNAME std::string("localhost")

class Channel;

class Commands
{
	public:
		static void	Pass(Client &client, const std::string& passwrd);
		static void	Nick(Client &client, const std::string& nickname);
		static void	User(Client &client, const std::string& username, const std::string& realname);
		static void Join(Client &client, const std::string& channelName, const std::string& password);
		static void Mode(Channel &channel, const std::string& mode);
		// static void Mode(Channel &channel, const std::string& mode, const std::string& arg);
};

void	ft_send(const int& fd, const std::string& msg);

#endif

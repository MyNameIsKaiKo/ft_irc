#ifndef CLIENT_HPP
# define CLIENT_HPP

# include <iostream>
# include "defines_msg.hpp"

class	Client {
	public:
		Client(int fd);
		~Client();
		void	appendBuffer(const std::string& data);

		//getFunc
		int				getFd() const;
		std::string		getRealname() const;
		std::string		getUsername() const;
		std::string		getNickname() const;
		std::string		getCmd() const;
		std::string&	getBuffer();
		bool			getStatePasswrd() const;
		bool			getIsConnected() const;

		//setFunc
		void		setRealname(const std::string newNick);
		void		setUsername(const std::string newNick);
		void		setNickname(const std::string newNick);
		void		setCmd(const std::string cmd);
		void		setStatePasswrd(bool val);
		void		setIsConnected(bool val);

		bool		operator==(const Client& other) const;
		bool		operator!=(const Client& other) const;

	private:
		int			_fd;
		std::string	_realname;
		std::string	_username;
		std::string	_nickname; //doit etre unique + voir regle
		std::string	_linecmd;
		std::string	_recvBuffer;
		bool		_password;
		bool		_isConnected;
};

#endif

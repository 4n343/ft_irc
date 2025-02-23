#pragma once

#include <iostream>
#include <string>
#include <exception>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <cstdlib>
#include <cctype>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iterator>
#include <map>

class client {
	std::string		nick;
	std::string		user;
	std::string		realname;
	std::string		ip;
	int				clientfd;
	bool			flag;
	bool			Log;
	bool			pass_validated; 
    bool			nick_validated; 
	bool			User_validated;
	bool 			Auth;
	
	public :
		bool		isChanged;
					client();
					~client();
		bool		operator==(const client &rhs);
		client		&operator=(const client &rhs);
		void		setNickname(std::string nick);
		void		set_user(std::string user);
		void		set_realname(std::string realname);
		void		set_ip(std::string ip);
		void		set_clientfd(int clientfd);
		void		set_flag(bool Auth);
		void		set_Log(bool Log);
		void		setPassValidated(bool validated) { pass_validated = validated; }
    	void		setNicknameValidated(bool validated) { nick_validated = validated; }
		void		setUserValidated(bool validated) { User_validated = validated; }
		bool		getUserValidated() const { return User_validated; }
	
		int			get_clientfd() const;
		bool		get_flag() const;
		bool		get_Log() const;
		bool 		isAuth() const { return Auth; };
		void 		setAuth(bool Auth) { this->Auth = Auth; };	
		bool		getPassValidated() const { return pass_validated; }
    	bool		getNicknameValidated() const { return nick_validated; }
		std::string getNickname() const;
		std::string get_user() const;
		std::string get_realname() const;
		std::string get_ip() const;
};
std::ostream& operator<< (std::ostream& os, const client& client);
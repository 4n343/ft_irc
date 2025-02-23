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
#include "client.hpp"
#include "channel.hpp"
#include <vector>
#include <poll.h>
#include <sys/errno.h>
#include <cstdlib>
#include <string>
#include <csignal>

class Server {
    private :
		int						port;
		std::string				password;
		int						fd_socket;
		int						ser;
		int						number_fds;
		int						cnx;
		struct sockaddr_in		server_address;
		std::map<int, std::string> message_accumulator;
		static bool 			signal;
	public :
		struct sockaddr_in				address;
		std::vector <struct pollfd >	fds;
		socklen_t						lenadress;
		std::map<int, client>			clientList;
		std::map<std::string, Channel> 	channelList;
		// static std::string		message_accumulator;

					            Server(int port, std::string password);
					            ~Server();
		static void		        SignalHandler(int signum);
		void		            set_password(std::string password); 
		void		            set_port(int port);
		std::string             get_password(void) const;
		int			            get_port(void) const;
		bool 					rcv_message(Server &o_server, int indexI);
		void		            start_server(Server &o_server);
		void		            declarerreur(int flag);
		void		            bind_listen_socket();
		void		            create_socket();
		void					disconnect_client(int indexI);
	
};

void                        envMessage(int fd, const std::string& message);
void                        check_arguments(const std::string& port, const std::string& password);
bool                        check_password(const std::string& password);
bool                        is_number(const std::string& str);
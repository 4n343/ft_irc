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
#include <arpa/inet.h>
#include <ctime>
#include <map>
#include "../include/server.hpp"

class Command {
    private :

    public :
        static void handle_QUIT_command(Server &o_server, int clientFd);
        static void handle_PASS_command(Server &o_server, const std::string& command, int clientFd);
        static void handle_NICK_command(Server &o_server, const std::string& command, int clientFd);
        static void handle_USER_command(Server &o_server, const std::string& command, int clientFd);
        static void handle_JOIN_command(Server &o_server, const std::string& command, int clientFd);
        static void handle_PRIVMSG_command(Server &o_server, const std::string& command, int clientFd);
        static void handle_MODE_command(Server &o_server, const std::string& command, int clientFd);
        static void handle_TOPIC_command(Server &o_server, const std::string& command, int clientFd);
		static void handle_KICK_command(Server &o_server, const std::string &message, int clientFd);
		static void handle_INVITE_command(Server &o_server, const std::string &command, int clientFd);
};
std::vector<std::string> splitArguments(std::string argument);
std::vector<std::string> splitCommond(std::string command);
std::vector<std::string> split_Commond(std::string message);
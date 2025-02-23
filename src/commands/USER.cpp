#include "../../include/command.hpp"
#include "../../include/server.hpp"

int splitCommandUSER(const std::string command, std::string &username, std::string &hostname, std::string &servername, std::string &realname) {
    std::string                 buffer;
    std::vector<std::string>    arguments;

    std::stringstream ssCommand(command);
    while (std::getline(ssCommand, buffer, ' '))
        if (!buffer.empty())
            arguments.push_back(buffer);

    if (arguments.size() < 5)
        return 0;
    username = arguments[1];
    hostname = arguments[2];
    servername = arguments[3];
    if (arguments[4][0] == ':') {
        realname = arguments[4].substr(1);
        for (size_t indexI = 4; indexI < arguments.size(); ++indexI)
            realname += ' ' + arguments[indexI];
    } else
        realname = arguments[4];
    return 1;
}


void Command::handle_USER_command(Server &o_server, const std::string& command, int clientFd) {
	std::map<int, client>::iterator itClient;
    std::string                     username;
    std::string                     hostname;
    std::string                     servername;
    std::string                     realname;
    std::string                     nickname;

    //-----------------------------------------------------------------------------------------------
    if ((itClient = o_server.clientList.find(clientFd)) == o_server.clientList.end() || !itClient->second.getPassValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getNicknameValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    nickname = itClient->second.getNickname();
    username = itClient->second.get_user();
	//-------------------------------------------------------------------------------------------------
    //-----------------------------------------------------------------------------------------------
    if (!splitCommandUSER(command, username, hostname, servername, realname))
        return envMessage(clientFd, ':' + std::string(hostname) + " 461 USER :Not enough parameters\r\n");
    //-----------------------------------------------------------------------------------------------
	
    // Met à jour les informations utilisateur
    if (itClient != o_server.clientList.end()) {
        itClient->second.set_user(username);
        itClient->second.set_realname(realname);

        //modifer par un auter methode 
        if (!itClient->second.isAuth()) {
			std::string welcome;
			welcome.append("001 " + itClient->second.getNickname() + " :Welcome \r\n");
			size_t message_length = welcome.length();
			ssize_t bytes_sent;
			bytes_sent = send(clientFd, welcome.c_str(), message_length, 0);
            welcome.clear();
			welcome.append("002 " + itClient->second.getNickname() + " :Greetings, fellow chatter! Welcome to our lovely IRC community.\r\n");
			message_length = welcome.length();
			bytes_sent = send(clientFd, welcome.c_str(), message_length, 0);
			welcome.clear();
			welcome.append("003 " + itClient->second.getNickname() + " :If you need any help, simply type Bot :help for a list of available commands.\r\n");
			message_length = welcome.length();
			bytes_sent = send(clientFd, welcome.c_str(), message_length, 0);
			welcome.clear();
			welcome.append("004 " + itClient->second.getNickname() + " :We're glad to have you here, let's make some memories!\r\n");
			message_length = welcome.length();
			bytes_sent = send(clientFd, welcome.c_str(), message_length, 0);
			welcome.clear();
            itClient->second.setAuth(true);
        }
        itClient->second.setUserValidated(true);
    } else {
        envMessage(clientFd, "<- :irc User not found.\n");
    }
}

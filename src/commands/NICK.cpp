#include "../../include/command.hpp"

static int splitCommandNICK(std::string command, std::string &nickname) {
    std::string                 buffer;
    std::vector<std::string>    arguments;
    //----------------------------------------------
    std::stringstream ssCommand(command);
    while (std::getline(ssCommand, buffer, ' '))
        if (!buffer.empty())
            arguments.push_back(buffer);

    //----------------------------------------------
    if (arguments.size() != 2)
        return 0;
    //----------------------------------------------
    nickname = arguments[1];
    //----------------------------------------------
    return 1;
}

bool isValidNickname(const std::string& nickname) {
    if (nickname.empty())
        return false;
    if (std::isdigit(static_cast<unsigned char>(nickname[0])))
        return false;
    for (size_t i = 0; i < nickname.size(); ++i) {
        char ch = nickname[i];
        if (!std::isalnum(static_cast<unsigned char>(ch)) && \
            ch != '-' && ch != '_' && ch != '[' && ch != ']')
            return false;
    }
    return true;
}

void Command::handle_NICK_command(Server &o_server, const std::string& command, int clientFd) {
    std::string                                 nickname;
    std::string                                 nicknameChange;
    std::map<int, client>::iterator             itClient;
    std::map<std::string, Channel>::iterator    itChannel;
    char                                        hostname[255];
    struct sockaddr_in                          addr;
    socklen_t                                   addr_len;
    std::string                                 ipAddress;


    //-----------------------------------------------------------------------------------------------
    ipAddress = inet_ntoa(addr.sin_addr);
    addr_len = sizeof(addr);
    getpeername(clientFd, (struct sockaddr *)&addr, &addr_len);
    if (gethostname(hostname, sizeof(hostname)) != 0) {
        std::cerr << "Error getting hostname" << std::endl;
        return;
    }
    //-----------------------------------------------------------------------------------------------
    if ((itClient = o_server.clientList.find(clientFd)) == \
        o_server.clientList.end() || !itClient->second.getPassValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    //-------------------------------------------------------------------------------------------------------
    if (!splitCommandNICK(command, nickname))
        return envMessage(clientFd, ':' + std::string(hostname) + "461 NICK :Not enough parameters\r\n");
    //-------------------------------------------------------------------------------------------------------------------------------------
    if (!isValidNickname(nickname))
        return envMessage(clientFd, ':' + ipAddress + " 432 NICK :Invalid characters in nickname. Only alphanumeric characters are allowed\r\n");
    //--------------------------------------------------------------------------------------------------------------------------------------
    for (std::map<int, client>::iterator itClientList = o_server.clientList.begin(); itClientList != o_server.clientList.end(); ++itClientList) {
        if (!itClientList->second.getNickname().compare(nickname))
            return envMessage(clientFd, ':' + ipAddress + " 433 " + nickname + " :Nickname is already in use\r\n");
    }
    //--------------------------------------------------------------------------------------------------------------------------------------
    if (!itClient->second.isChanged) {
        itClient->second.setNickname(nickname);
        itClient->second.setNicknameValidated(true);
        itClient->second.isChanged = true;
    } //------------------------------------------------------------------------------------------------------------------------------------
    else {
        nicknameChange = itClient->second.getNickname();
        itClient->second.setNickname(nickname);
        itClient->second.setNicknameValidated(true);

        for (itChannel = o_server.channelList.begin(); itChannel != o_server.channelList.end(); ++itChannel) {
            itChannel->second.changeAdmin(itChannel, nicknameChange, nickname);
            itChannel->second.changeNickname(itChannel, nicknameChange, nickname); 
        }
    }
}

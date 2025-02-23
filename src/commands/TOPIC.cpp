#include "../../include/command.hpp"

static int splitCommandTOPIC(std::string command, std::string &channel_, std::string &viewChannel) {
    
    std::string                         buffer;
    std::vector<std::string>            arguments;
    std::vector<std::string>::iterator  itArgument;

    //----------------------------------------------------------------
    std::stringstream ssCommand(command);
    while (std::getline(ssCommand, buffer, ' '))
        if (!buffer.empty())
            arguments.push_back(buffer);
    if (!arguments.size() || arguments.size() == 1)
        return 0;
    if (arguments.size() == 2) {
        channel_ = arguments[1];
        return 2;
    }
    //-----------------------------------------------------------------
    if (arguments.size() >= 2)
        channel_ = arguments[1];
    //-----------------------------------------------------------------
    if (arguments.size() >= 3) {
        if ((*(itArgument = arguments.begin() + 2))[0] == ':') {
            viewChannel = itArgument->substr(1);
            ++itArgument;
            while (itArgument != arguments.end()) {
                viewChannel += ' ' + *itArgument;
                ++itArgument;
            }
        } else 
            viewChannel = arguments[2];
    } //---------------------------------------------------------------
    return 1;
}
//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
void Command::handle_TOPIC_command(Server &o_server, const std::string& command, int clientFd) {
    std::string                                 nickname, username, channel, viewChannel;
    std::map<std::string, Channel>::iterator    itChannel;
    std::map<int, client>::iterator             itClient;
    std::stringstream                           ssTime;
    int                                         splitStatus;

     //-----------------------------------------------------------------------------------------------
    char hostname[255];
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    getpeername(clientFd, (struct sockaddr *)&addr, &addr_len);
    ssTime << time(NULL);
    std::string ipAddress = inet_ntoa(addr.sin_addr);
    if (gethostname(hostname, sizeof(hostname)) != 0) {
        std::cerr << "Error getting hostname" << std::endl;
        return;
    }
    //-----------------------------------------------------------------------------------------------
    if ((itClient = o_server.clientList.find(clientFd)) == o_server.clientList.end() || !itClient->second.getPassValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getNicknameValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getUserValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    nickname = itClient->second.getNickname();
    username = itClient->second.get_user();
    //-----------------------------------------------------------------------------------------------
    if (!(splitStatus = splitCommandTOPIC(command, channel, viewChannel)))
        return envMessage(clientFd, ':' + std::string(hostname) + " 461 TOPIC :Not enough parameters\r\n");
    //-----------------------------------------------------------------------------------------------
    if ((itChannel = o_server.channelList.find(channel)) == o_server.channelList.end())
        return envMessage(clientFd, ':' + std::string(hostname) + " 403 " + nickname + ' ' + channel + " :No such channel\r\n");
    //-----------------------------------------------------------------------------------------------
    if (itChannel->second.getRestrictionsTOPIC()) {
        if (std::find(itChannel->second.getAdmins().begin(), itChannel->second.getAdmins().end(), nickname) == itChannel->second.getAdmins().end())
            return envMessage(clientFd, ':' + std::string(hostname) + " 482 " + nickname + ' ' + channel + " :You're not a channel operator\r\n");
    }
    //-----------------------------------------------------------------------------------------
    if (splitStatus != 2) {
        itChannel->second.setViewChannel(viewChannel);
        return envMessage(clientFd, ':' + nickname + "!~" + username + '@' + ipAddress + " TOPIC " + channel + ' ' + viewChannel + "\r\n");
    }
    envMessage(clientFd, ':' + std::string(hostname) + " 332 " + nickname + ' ' + channel + " :" + itChannel->second.getViewChannel() + "\r\n");
    envMessage(clientFd, ':' + std::string(hostname) + " 333 " + nickname + ' ' + channel + ' ' + nickname + "!~" + username + '@' + ipAddress + ' ' + ssTime.str() + "\r\n");
}
#include "../../include/command.hpp"

int splitCommandPRIVMSG(const std::string &command, std::string &channel, std::string &nickname, std::string &message) {
    std::string                         buffer;
    std::vector<std::string>            arguments;
    std::vector<std::string>::iterator  itArgument;

    //---------------------------------------------------
    std::stringstream ssCommand(command);
    while (std::getline(ssCommand, buffer, ' ')) {
        if (!buffer.empty())
            arguments.push_back(buffer);
    }
    //---------------------------------------------------
    if (arguments.size() < 3)
        return 0;
    //--------------------------------------
    if (arguments[1][0] == '#')
        channel = arguments[1];
    else
        nickname = arguments[1];
    //------------------------------------------------------------------
    if (arguments.size() >= 3) {
        if ((*(itArgument = arguments.begin() + 2))[0] == ':') {
            message = itArgument->substr(1);
            ++itArgument;
            while (itArgument != arguments.end()) {
                message += ' ' + *itArgument;
                ++itArgument;
            }
        } else 
            message = arguments[2];
    }//------------------------------------------------------------------
    return 1;
}

//--------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------
void Command::handle_PRIVMSG_command(Server &o_server, const std::string& command, int clientFd) {
    std::string                                 channelName, nickname, username, targetNickname, message, channel;
    std::map<std::string, Channel>::iterator    itChannel;
    std::map<int, client>::iterator             itClient;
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
    //---------------------------------------------------------------------------------------------------------------------
    if ((itClient = o_server.clientList.find(clientFd)) == o_server.clientList.end() || !itClient->second.getPassValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getNicknameValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getUserValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    nickname = itClient->second.getNickname();
    username = itClient->second.get_user();
    //-----------------------------------------------------------------------------------------------------------------------
    if (!splitCommandPRIVMSG(command, channel, targetNickname, message))
        return envMessage(clientFd, ':' + std::string(hostname) + " 461 PRIVMSG :Not enough parameters\r\n");
    //-----------------------------------------------------------------------------------------------------------------------------------
    if (!channel.empty()) {
        //---------------------------------------------------------------------------------------------------------------------------------------------
        if ((itChannel = o_server.channelList.find(channel)) == o_server.channelList.end())
            return envMessage(clientFd, ':' + std::string(hostname) + " 403 " + nickname + ' ' + channel + " :No such channel\r\n");
        //------------------------------------------------------------------------------------------------------------------------------------------------
        if (std::find(itChannel->second.getClients().begin(), itChannel->second.getClients().end(), clientFd) == itChannel->second.getClients().end())
            return envMessage(clientFd, ':' + std::string(username) + " 401 " + nickname + ' ' + \
                targetNickname + channel + " :Cannot send to channel (not a member)\n");
        //-----------------------------------------------------------------------------------------------
        for (size_t index = 0; index < itChannel->second.getClients().size(); ++index) {
            if (itChannel->second.getClients()[index] != clientFd)
                envMessage(itChannel->second.getClients()[index], ':' + nickname + "!~" + username + '@' + ipAddress + " PRIVMSG " + channel + " :" + message + "\r\n");
        }
        return ;
    } //-------------------------------------------------------------------------------------------------
    if (!targetNickname.empty()) {
        for (itClient = o_server.clientList.begin(); itClient != o_server.clientList.end(); ++itClient) {
            if (!itClient->second.getNickname().compare(targetNickname))
                return envMessage(itClient->first, ':' + nickname + "!~" + username + '@' + ipAddress + " PRIVMSG " + channel + " :" + message + "\r\n");
        }
        envMessage(clientFd, ':' + std::string(username) + " 401 " + nickname + ' ' + targetNickname + " :No such nickname\r\n");
    }
}
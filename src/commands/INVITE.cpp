#include "../../include/command.hpp"

int splitCommandINVITE(const std::string command, \
    std::string &channel, std::string &nickname) {
    std::string                 buffer;
    std::vector<std::string>    arguments;
    //--------------------------------------------------
    std::stringstream ssCommand(command);
    while (std::getline(ssCommand, buffer, ' '))
        if (!buffer.empty())
            arguments.push_back(buffer);
    if (arguments.size() != 3)
        return 0;
    //--------------------------------------------------
    channel = arguments[1];
    nickname = arguments[2];
    //--------------------------------------------------
    return 1;
}

void Command::handle_INVITE_command(Server &o_server, const std::string &command, int clientFd) {
    std::string                                 channel, nickname, username, targetNickname;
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
    if (!splitCommandINVITE(command, channel, targetNickname))
        return envMessage(clientFd, ':' + std::string(hostname) + " 461 INVITE :Not enough parameters\r\n");
    //-----------------------------------------------------------------------------------------------
    if ((itChannel = o_server.channelList.find(channel)) == o_server.channelList.end())
        return envMessage(clientFd, ':' + std::string(hostname) + " 403 " + nickname + ' ' + channel + " :No such channel\r\n");
    //-----------------------------------------------------------------------------------------------
    itChannel->second.setInvite(targetNickname);
}

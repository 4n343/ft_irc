#include "../../include/command.hpp"

static void freeClient(std::map<std::string, Channel> &channelList, const std::string nickname, const int clientFd) {
    std::map<std::string, Channel>::iterator itChannel;

    for (itChannel = channelList.begin(); itChannel != channelList.end(); ++itChannel) {
        itChannel->second.deleteAdmin(itChannel, nickname);
        itChannel->second.deleteNickname(itChannel, nickname);
        itChannel->second.deleteClient(itChannel, clientFd);
        itChannel->second.deleteInvite(itChannel, nickname);
    }
}

static void deleteChannel(std::map<std::string, Channel> &channelList) {
    std::map<std::string, Channel>::iterator itChannel;

    for (itChannel = channelList.begin(); itChannel != channelList.end();) {
        if (itChannel->second.getClients().empty()) {
            itChannel = channelList.erase(itChannel);
        } else
            ++itChannel;
    }
}

void Command::handle_QUIT_command(Server &o_server, int clientFd) {
    std::map<std::string, Channel>::iterator    itChannel;
    std::map<int, client>::iterator             itClient;
    std::string                                 nickname, username;
    char                                        hostname[255];
    struct sockaddr_in                          addr;
    socklen_t                                   addr_len;
    std::string                                 ipAddress;

    //----------------------------------------------------------------
    addr_len = sizeof(addr);
    getpeername(clientFd, (struct sockaddr *)&addr, &addr_len);
    ipAddress = inet_ntoa(addr.sin_addr);
    if (gethostname(hostname, sizeof(hostname)) != 0) {
        std::cerr << "Error getting hostname" << std::endl;
        return;
    }
    //-------------------------------------------------------------------------------------------------------------------------
    if ((itClient = o_server.clientList.find(clientFd)) == o_server.clientList.end() || !itClient->second.getPassValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getNicknameValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getUserValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    nickname = itClient->second.getNickname();
    username = itClient->second.get_user();
    //----------------------------------------------------------------------------------------------------------------------------
    envMessage(clientFd, ':' + nickname + "!~" + username + '@' + ipAddress + " QUIT Quit\r\n");
    for (itChannel = o_server.channelList.begin(); itChannel != o_server.channelList.end(); ++itChannel) {
        Channel &currentChannel = itChannel->second;
        std::vector<int> clientsInChannel = currentChannel.getClients(); 
        
        if (std::find(clientsInChannel.begin(), clientsInChannel.end(), clientFd) != clientsInChannel.end()) {
            for (size_t indexI = 0; indexI < clientsInChannel.size(); ++indexI) {
                if (clientsInChannel[indexI] != clientFd)
                    envMessage(clientsInChannel[indexI], ':' + nickname + "!~" + username + '@' + ipAddress + " QUIT Quit\r\n");
            }
        }
    }
    //----------------------------------------------------------------------------------------------------------------------------
    freeClient(o_server.channelList, nickname, clientFd);
    deleteChannel(o_server.channelList);
    close(clientFd);
    o_server.clientList.erase(clientFd);
}

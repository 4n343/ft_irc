#include "../../include/command.hpp"

static void channelsHashtag(std::vector<std::string> &channels, \
    std::string nickname, int clientFd) {
    std::vector<std::string>::iterator itChannel = channels.begin();
    while (itChannel != channels.end()) {
        if ((*itChannel)[0] != '#') {
            envMessage(clientFd, \
                "<- :irc 403 " + nickname + ' ' + \
                (*itChannel) + ' ' + ":No such channel\n");
            channels.erase(itChannel);
        } else ++itChannel;
    }
}
//----------------------------------------------------------------
//----------------------------------------------------------------
static void passwordHandle(std::vector<std::string> &channels, std::vector<std::pair<int, std::string> > &passwords) {
    if (!passwords.empty())
        while (passwords.size() < channels.size())
            passwords.push_back(std::make_pair(0, ""));
    else
        while (passwords.size() < channels.size())
            passwords.push_back(std::make_pair(0, ""));
}
//----------------------------------------------------------------
//----------------------------------------------------------------
static int splitCommandJOIN(std::string command, std::vector<std::string> &channels, std::vector<std::pair<int, std::string> > &passwords) {
    std::string                 buffer;
    std::vector<std::string>    arguments;
    //--------------------------------------------------
    std::stringstream ssCommand(command);
    while (std::getline(ssCommand, buffer, ' '))
        if (!buffer.empty())
            arguments.push_back(buffer);
    if (!arguments.size() || arguments.size() == 1)
        return 0;
    //--------------------------------------------------
    if (arguments.size() >= 2) {
        std::stringstream ssChannels(arguments[1]);
        while (std::getline(ssChannels, buffer, ','))
            if (!buffer.empty())
                channels.push_back(buffer);
    }
    //--------------------------------------------------
    if (arguments.size() >= 3) {
        std::stringstream ssPasswords(arguments[2]);
        while (std::getline(ssPasswords, buffer, ','))
            if (!buffer.empty())
               passwords.push_back(std::make_pair(1, buffer));
    }
    //--------------------------------------------------
    return 1;
}
//----------------------------------------------------------------
//----------------------------------------------------------------
void Command::handle_JOIN_command(Server &o_server, const std::string& command, int clientFd) {
    std::string                                 nickname, username;
    std::vector<std::string>                    nicknames, admins, channels;
    std::vector<std::pair<int, std::string> >   passwords;
    std::vector<int>                            clients;
    std::map<std::string, Channel>::iterator    itChannel;
    std::map<int, client>::iterator             itClient;
    char                                        hostname[255];
    struct sockaddr_in                          addr;
    socklen_t                                   addr_len;
    std::string                                 ipAddress;

    //-----------------------------------------------------------------------------------------------------
    ipAddress = inet_ntoa(addr.sin_addr);
    addr_len = sizeof(addr);
    getpeername(clientFd, (struct sockaddr *)&addr, &addr_len);
    if (gethostname(hostname, sizeof(hostname)) != 0) {
        std::cerr << "Error getting hostname" << std::endl;
        return;
    }
    //-----------------------------------------------------------------------------------------------------
    if ((itClient = o_server.clientList.find(clientFd)) == o_server.clientList.end() || !itClient->second.getPassValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getNicknameValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getUserValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    nickname = itClient->second.getNickname();
    username = itClient->second.get_user();
    //-----------------------------------------------------------------------------------------------------
    if (!splitCommandJOIN(command, channels, passwords))
        return envMessage(clientFd, ':' + std::string(hostname) + " 461 JOIN :Not enough parameters\r\n");
    //-----------------------------------------------------------------------------------------------------
    channelsHashtag(channels, nickname, clientFd);
    if (channels.empty()) return ;
    passwordHandle(channels, passwords);
    // //----------------------------------------------------------------------------------------------------------------
    for (size_t indexI = 0; indexI < channels.size(); ++indexI) {
    //------------------------------------------------------------------------------------------------------------
        if ((itChannel = o_server.channelList.find(channels[indexI])) == o_server.channelList.end()) {
            o_server.channelList[channels[indexI]] = Channel(channels[indexI], passwords[indexI], nickname, clientFd);
            envMessage(clientFd, ':' + nickname + "!~" + username + '@' + ipAddress + " JOIN " + channels[indexI] + "\r\n");
            envMessage(clientFd, ':' + std::string(hostname) + " 353 " + nickname + " = " + channels[indexI] + " :@" + nickname + '\n');
            envMessage(clientFd, ':' + std::string(hostname) + " 366 " + nickname + " " + channels[indexI] + " :End of NAMES list\n");
    //------------------------------------------------------------------------------------------------------------
        } else {
            //--------------------------------------------------------------------------------------------------------
            for (size_t indexI = 0; indexI < itChannel->second.getNicknames().size(); ++indexI)
                if (itChannel->second.getNicknames()[indexI] == nickname) return ;
            //--------------------------------------------------------------------------------------------------------
            if (itChannel->second.getPassword().first != 0 && itChannel->second.getPassword().second != passwords[indexI].second) {
                if (itChannel->second.getPassword().first == 1)
                    return envMessage(clientFd, ':' + std::string(hostname) + " 475 " + nickname + ' ' + channels[indexI] + " :Cannot join channel\r\n");
                else if (itChannel->second.getPassword().first == 2)
                    return envMessage(clientFd, ':' + std::string(hostname) + " 475 " + nickname + ' ' + channels[indexI] + " :Cannot join channel (+k)\r\n");
            }
            //--------------------------------------------------------------------------------------------------------
            if (itChannel->second.getInviteOnly()) {
                if (std::find(itChannel->second.getInvite().begin(), itChannel->second.getInvite().end(), nickname) == itChannel->second.getInvite().end())
                    return envMessage(clientFd, ':' + std::string(hostname) + " 473 " + nickname + ' ' + channels[indexI] + " :Cannot join channel (+i)\r\n");
            }
            //--------------------------------------------------------------------------------------------------------
            if (itChannel->second.getLimit().first && static_cast<std::size_t>(itChannel->second.getLimit().second) == itChannel->second.getClients().size())
                return envMessage(clientFd, ':' + std::string(hostname) + " 471 " + nickname + ' ' + channels[indexI] + " :cannot join channel (+l)\r\n");
            //--------------------------------------------------------------------------------------------------------
            itChannel->second.setClient(clientFd);
            itChannel->second.setNickname(nickname);
            admins = itChannel->second.getAdmins();
            nicknames = itChannel->second.getNicknames();
            clients = itChannel->second.getClients();
            //--------------------------------------------------------------------------------------------------------
            envMessage(clientFd, ':' + nickname + "!~" + username + '@' + ipAddress + " JOIN " + channels[indexI] + "\r\n");
            envMessage(clientFd, ':' + std::string(hostname) + " 353 " + nickname + " = " + channels[indexI] + " :");
            for (size_t indexJ = 0; indexJ < nicknames.size(); ++indexJ) {
                if (std::find(admins.begin(), admins.end(), nicknames[indexJ]) != admins.end())
                    envMessage(clientFd, "@" + nicknames[indexJ] + ' ');
                else
                    envMessage(clientFd, nicknames[indexJ] + ' ');
            }
            envMessage(clientFd, "\r\n:" + std::string(hostname) + " 366 " + nickname + " " + channels[indexI] + " :End of NAMES list\n");
            //--------------------------------------------------------------------------------------------------------
            for (size_t indexJ = 0; indexJ < clients.size(); ++indexJ)
                if (clientFd != clients[indexJ])
                    envMessage(clients[indexJ], ':' + nickname + "!~" + username + '@' + ipAddress + " JOIN " +  channels[indexI] + "\r\n");
            //--------------------------------------------------------------------------------------------------------
        }
    }
}
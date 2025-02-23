#include "../../include/command.hpp"

static int splitCommandMODE(std::string command,std::string &channel_, \
    std::string &mode, std::vector<std::string> &values) {
    std::string                         buffer;
    std::vector<std::string>            arguments;
    std::vector<std::string>::iterator  itArgument;

    //--------------------------------------------------------
    std::stringstream ssCommand(command);
    while (std::getline(ssCommand, buffer, ' '))
        if (!buffer.empty())
            arguments.push_back(buffer);
    if (arguments.size() == 2) {
        channel_ = arguments[1];
        return 2;
    }
    //---------------------------------------------------------
    if (arguments.size() >= 2)
        channel_ = arguments[1];
    //---------------------------------------------------------
    if (arguments.size() >= 3)
        mode = arguments[2];
    //---------------------------------------------------------
    if (arguments.size() >= 4) {
        itArgument = arguments.begin() + 3;
        while (itArgument != arguments.end()) {
            values.push_back(*itArgument);
            ++itArgument;
        }
    }
    return 1;
}
//-------------------------------------------------------------------
//-------------------------------------------------------------------
static void I_MODE(std::map<std::string, Channel>::iterator \
    &itChannel, const bool sign) {

    if (sign) {
        itChannel->second.setMode('i', "");
        itChannel->second.setInviteOnly(true);
    } else {
        itChannel->second.deleteMode('i');
        itChannel->second.setInviteOnly(false);
    }
}
//-------------------------------------------------------------------
//-------------------------------------------------------------------
static void T_MODE(std::map<std::string, Channel>::iterator &itChannel, const bool sign) {
    if (sign) {
        itChannel->second.setMode('t', "");
        itChannel->second.setRestrictionsTOPIC(true);
    } else {
        itChannel->second.deleteMode('t');
        itChannel->second.setRestrictionsTOPIC(false);
    }
}
//-------------------------------------------------------------------
//-------------------------------------------------------------------
static void K_MODE(std::map<std::string, Channel>::iterator &itChannel, const bool sign, \
    std::vector<std::string>::iterator &itValue, std::vector<std::string>::iterator itValueEnd) {
    std::string password;
    int         status;
    
    if (itValue != itValueEnd) {
        status = 2;
        password = *itValue;
        ++itValue;
    } else {
        status = 0;
        password = "";
    }
    if (sign) {
        itChannel->second.setMode('k', password);
        itChannel->second.setPassword(std::make_pair(status, password));
    }
    else {
        itChannel->second.deleteMode('k');
        itChannel->second.setPassword(std::make_pair(0, ""));
    }
}
//-------------------------------------------------------------------
//-------------------------------------------------------------------
static void O_MODE(std::map<std::string, Channel>::iterator &itChannel,
    const bool sign, std::vector<std::string>::iterator &itValue,
    std::vector<std::string>::iterator itValueEnd) {
    std::string newAdmin;
    
    if (itValue != itValueEnd) {
        newAdmin = *itValue;
        std::cout << newAdmin << std::endl;
        if (std::find(itChannel->second.getNicknames().begin(), \
            itChannel->second.getNicknames().end(), \
            newAdmin) == itChannel->second.getNicknames().end()) {
            return ;
        }
        ++itValue; 
    } else
        return;
    
    if (sign) {
        itChannel->second.setMode('o', newAdmin);
        itChannel->second.setAdmin(newAdmin);
    }
    else {
        itChannel->second.deleteMode('o');
        itChannel->second.deleteAdmin(itChannel, newAdmin);
    }
}
//-------------------------------------------------------------------
//-------------------------------------------------------------------
static void L_MODE(std::map<std::string, Channel>::iterator &itChannel, const bool sign, \
    std::vector<std::string>::iterator &itValue, std::vector<std::string>::iterator itValueEnd) {
    std::string valueLimit;
    int         limit;

    if (itValue != itValueEnd) {
        valueLimit = *itValue;
        if (!is_number(valueLimit))
            return ;
        if ((limit = std::atoi(valueLimit.c_str())) < 2)
            return ;
        if (sign) {
            itChannel->second.setMode('l', valueLimit);
            itChannel->second.setLimit(true, limit);
        }
        else {
            itChannel->second.deleteMode('l');
            itChannel->second.setLimit(false, 0);
        }
        ++itValue;
    } else {
        if (sign)
            return ;
        itChannel->second.deleteMode('l');
        itChannel->second.setLimit(false, 0);
    }
}
//-------------------------------------------------------------------
//-------------------------------------------------------------------
void Command::handle_MODE_command(Server &o_server, const std::string& command, int clientFd) {
    std::string                                 channel_, nickname, username, mode, response;
    std::vector<std::string>                    values, admins;
    std::map<std::string, Channel>::iterator    itChannel;
    std::map<int, client>::iterator             itClient;
    int                                         splitStatus;
    bool                                        sign;
    char                                        hostname[255];
    struct sockaddr_in                          addr;
    socklen_t                                   addr_len;
    std::string                                 ipAddress;
    std::stringstream                           ssTime;


    //-----------------------------------------------------------------------------------------------
    ipAddress = inet_ntoa(addr.sin_addr);
    addr_len = sizeof(addr);
    getpeername(clientFd, (struct sockaddr *)&addr, &addr_len);
    if (gethostname(hostname, sizeof(hostname)) != 0) {
        std::cerr << "Error getting hostname" << std::endl;
        return;
    }
    ssTime << time(0);
    //------------------------------------------------------------------------------------------------------------------------
    if ((itClient = o_server.clientList.find(clientFd)) == o_server.clientList.end() || !itClient->second.getPassValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getNicknameValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    if (!itClient->second.getUserValidated())
        return envMessage(clientFd, ':' + std::string(hostname) + "451 * :You have not registered\r\n");
    nickname = itClient->second.getNickname();
    username = itClient->second.get_user();
    //-------------------------------------------------------------------------------------------------------------------------
    if (!(splitStatus = splitCommandMODE(command, channel_, mode, values)))
        return envMessage(clientFd, ':' + std::string(hostname) + " 461 " + nickname + " MODE :Not enough parameters\r\n");
    //--------------------------------------------------------------------------------------------------------
    if ((itChannel = o_server.channelList.find(channel_)) == o_server.channelList.end())
        return envMessage(clientFd, ':' + std::string(hostname) + " 403 " + nickname + ' ' + channel_ + " :No such channel\r\n");
    //--------------------------------------------------------------------------------------------------------
    if (splitStatus == 2) {
        if (!itChannel->second.getModeList().size())
            return ;
        for (size_t indexI = 0; indexI < itChannel->second.getModeList().size(); ++indexI)
            response += itChannel->second.getModeList()[indexI].first;
        response += ' ';
        for (size_t indexI = 0; indexI < itChannel->second.getModeList().size(); ++indexI)
            response += itChannel->second.getModeList()[indexI].second + ' ';
        envMessage(clientFd, ':' + std::string(hostname) + " 324 " + nickname + ' ' + channel_ + ' ' + response + "\r\n");
        envMessage(clientFd, ':' + std::string(hostname) + " 329 " + nickname + ' ' + channel_ + ' ' + nickname + ' ' + ssTime.str() + "\r\n");
        return ;
    }
    //--------------------------------------------------------------------------------------------------------------------------
    if (std::find(itChannel->second.getAdmins().begin(), itChannel->second.getAdmins().end(), nickname) == itChannel->second.getAdmins().end())
        return envMessage(clientFd, ':' + std::string(hostname) + " 482 " + nickname + ' ' + channel_ + " :You're not a channel operator\r\n");
    //---------------------------------------------------------------------------------------------------------------------------
    if (!itChannel->second.getModeList().size())
        itChannel->second.setMode('+', "");
    std::vector<std::string>::iterator itValue = values.begin();
    std::vector<std::string>::iterator itValueEnd = values.end();
    sign = true;
    for (size_t indexI = 0; indexI < mode.size(); ++indexI) {
        if (mode[indexI] == '+' || mode[indexI] == '-') {
            sign = (mode[indexI] == '-') ? false : true;
        } else {
            switch (mode[indexI]) {
                case 'i':
                    I_MODE(itChannel, sign);
                    break;
                case 't':
                    T_MODE(itChannel, sign);
                    break;
                case 'k':
                    K_MODE(itChannel, sign, itValue, itValueEnd);
                    break;
                case 'o':
                    O_MODE(itChannel, sign, itValue, itValueEnd);
                    break;
                case 'l':
                    L_MODE(itChannel, sign, itValue, itValueEnd);
                    break;
                default:
                    envMessage(clientFd, "472 " + nickname + ' ' + mode[indexI] + " :Unknown mode\r\n");
                    break;
            }
        }
    }
    if (splitStatus != 2)
        envMessage(clientFd, ':' + nickname + "!~" + username + '@' + ipAddress + " MODE " + channel_ + ' ' + mode + "\r\n");
}
#include "../include/channel.hpp"

Channel::Channel(std::string channel, std::pair<int, std::string> password, std::string nickname, int clientFd) : \
    limit(false, 0), channel(channel), password(password), viewChannel("You're not on that channel") , inviteOnly(false), restrictionsTOPIC(false) {
    this->adminList.push_back(nickname);
    this->clientsList.push_back(clientFd);
    this->nicknamesList.push_back(nickname);
    this->modesList.push_back(std::make_pair('+', ""));
}
Channel::Channel() {}
Channel::~Channel() {}
//---------------------------------------------------------------------------------------------------------------------
void Channel::setChannel(std::string channel) {
    this->channel = channel;
}
void Channel::setPassword(std::pair<int, std::string> password) {
    this->password = password;
}
void Channel::setAdmin(const std::string admin) {
    this->adminList.push_back(admin);
}
void Channel::setNickname(const std::string new_nick) {
    nicknamesList.push_back(new_nick);
}
void Channel::setClient(const int fd_client) {
    this->clientsList.push_back(fd_client);
}
void Channel::setInviteOnly(const bool inviteOnly) {
    this->inviteOnly = inviteOnly;
}
void Channel::setRestrictionsTOPIC(bool restrictionsTOPIC) {
    this->restrictionsTOPIC = restrictionsTOPIC;
}
void Channel::setViewChannel(const std::string viewChannel) {
    this->viewChannel = viewChannel;
}
void Channel::setLimit(bool isLimited, int limit) {
    this->limit.first = isLimited;
    this->limit.second = limit;
}
void Channel::setInvite(std::string nickname) {
    this->inviteList.push_back(nickname);
}
void Channel::setMode(char mode, std::string value) {
    std::cout << mode << std::endl;
    std::cout << value << std::endl;
    //if (std::find(this->modesList.begin(), this->modesList.end(), mode) == this->modesList.end())
        this->modesList.push_back(std::make_pair(mode, value));
}
//-----------------------------------------------------------------------------------------------------------------
std::string  &Channel::getChannel(void) {
    return this->channel;
}
std::pair<int, std::string>  &Channel::getPassword(void) {
    return this->password;
}
std::vector<std::string> &Channel::getAdmins(void) {
    return adminList;
}
std::vector<std::string> &Channel::getNicknames(void) {
    return nicknamesList;
}
std::vector<int> &Channel::getClients() {
    return clientsList;
}
bool Channel::getInviteOnly(void) {
    return this->inviteOnly;
}
bool Channel::getRestrictionsTOPIC(void) {
    return this->restrictionsTOPIC;
}
std::pair<bool, int> &Channel::getLimit(void)  {
    return this->limit;
}
std::string &Channel::getViewChannel(void)  {
    return this->viewChannel;
}
std::vector<std::string> &Channel::getInvite(void) {
    return this->inviteList;
}
std::vector<std::pair<char, std::string> > &Channel::getModeList(void) {
    return this->modesList;
}
//--------------------------------------------------------------------------------------------------------------------------------------------
void Channel::changeAdmin(std::map<std::string, Channel>::iterator &itChannel, std::string const oldAdmin, std::string const admin) {
    std::vector<std::string> admins = itChannel->second.getAdmins();
    for (size_t indexI = 0; indexI < admins.size(); ++indexI)
        if (!admins[indexI].compare(oldAdmin))
            this->adminList[indexI] = admin;
}
void Channel::changeNickname(std::map<std::string, Channel>::iterator &itChannel, std::string const oldNickname, std::string const nickname) {
    std::vector<std::string> nicknames = itChannel->second.getNicknames();
    for (size_t indexI = 0; indexI < nicknames.size(); ++indexI)
        if (!nicknames[indexI].compare(oldNickname))
            this->nicknamesList[indexI] = nickname;
}
void Channel::deleteAdmin(std::map<std::string, Channel>::iterator &itChannel, std::string const admin) {
    std::vector<std::string> admins = itChannel->second.getAdmins();
    for (size_t indexI = 0; indexI < admins.size(); ++indexI)
        if (!admins[indexI].compare(admin))
            this->adminList.erase(this->adminList.begin() + indexI);
}
void Channel::deleteNickname(std::map<std::string, Channel>::iterator &itChannel, const std::string nickname) {
    std::vector<std::string> nicknames = itChannel->second.getNicknames();
    for (size_t indexI = 0; indexI < nicknames.size(); ++indexI)
        if (!nicknames[indexI].compare(nickname))
            this->nicknamesList.erase(this->nicknamesList.begin() + indexI);
}
void Channel::deleteClient(std::map<std::string, Channel>::iterator &itChannel, const int clientFd) {
    std::vector<int> clients = itChannel->second.getClients();
    for (size_t indexI = 0; indexI < clients.size(); ++indexI) {
        if (clients[indexI] == clientFd)
            this->clientsList.erase(this->clientsList.begin() + indexI);
    }
}
void Channel::deleteInvite(std::map<std::string, Channel>::iterator &itChannel, const std::string nickname) {
    std::vector<std::string> invite = itChannel->second.getInvite();
    for (size_t indexI = 0; indexI < invite.size(); ++indexI)
        if (invite[indexI] == nickname)
            this->inviteList.erase(this->inviteList.begin() + indexI);
}
void Channel::deleteMode(char mode) {
    std::vector<std::pair<char, std::string> >::iterator itMode = this->getModeList().begin();
    while (itMode != this->getModeList().end()) {
        if (itMode->first == mode) {
            this->modesList.erase(itMode);
            return ;
        }
        ++itMode;
    }
}



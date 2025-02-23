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
#include <map>

class Channel {
    private :
        std::pair<bool, int>            limit;
        std::string                     channel;
        std::pair<int, std::string>     password;
        std::string                     viewChannel;
        bool                            inviteOnly;
        bool                            restrictionsTOPIC;

        std::vector<std::pair<char, std::string> >    modesList;
        std::vector<std::string>        valuesModesList;
        std::vector<std::string>        adminList;
        std::vector<std::string>        inviteList;
        std::vector<std::string>        nicknamesList;
        std::vector<int>                clientsList;

    public :
                                            Channel();
										    ~Channel();
        								    Channel(std::string channel, std::pair<int, std::string> password, std::string nickname, int clientFd);

        void                                setChannel(std::string channel);
        void                                setPassword(std::pair<int, std::string> password);
        void                                setAdmin(const std::string new_admin);
        void                                setNickname(const std::string new_nick);
        void                                setClient(const int new_client);
        void                                setLimit(const bool limited, const int limit);
        void                                setInviteOnly(const bool inviteOnly);
        void                                setViewChannel(const std::string viewChannel);
        void                                setRestrictionsTOPIC(bool restrictionsTOPIC);
        void                                setInvite(std::string nickname);
        void                                setMode(char mode, std::string value);

        std::string                                 &getChannel(void);
        std::pair<int, std::string>                 &getPassword(void);
        std::vector<std::string>                    &getAdmins(void);
        std::vector<std::string>                    &getNicknames(void);
		std::vector<int>  		                    &getClients();
        std::pair<bool, int>                        &getLimit(void);
        std::string                                 &getViewChannel(void);
        bool                                        getInviteOnly(void);
        bool                                        getRestrictionsTOPIC(void);
        std::vector<std::string>                    &getInvite(void);
        std::vector<std::pair<char, std::string> >  &getModeList(void);

        void                                changeAdmin(std::map<std::string, Channel>::iterator &itChannel, std::string const oldAdmin, std::string const admin);
        void                                changeNickname(std::map<std::string, Channel>::iterator &itChannel, std::string const oldNickname, std::string const nickname);
        void                                deleteAdmin(std::map<std::string, Channel>::iterator &itChannel, std::string const admin);
        void                                deleteNickname(std::map<std::string, Channel>::iterator &itChannel, const std::string nickname);
        void                                deleteClient(std::map<std::string, Channel>::iterator &itChannel, const int clientFd);
        void                                deleteInvite(std::map<std::string, Channel>::iterator &itChannel, const std::string nickname);
        void                                deleteMode(char mode);
};
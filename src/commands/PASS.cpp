#include "../../include/command.hpp"

int splitPASS(const std::string registerCommand, \
    std::string &password) {
    std::string                 buffer;
    std::vector<std::string>    arguments;

    //-------------------------------------------------------
    std::stringstream ssRegisterCommand(registerCommand);
    while (std::getline(ssRegisterCommand, buffer, ' '))
        if (!buffer.empty())
            arguments.push_back(buffer);
    //-------------------------------------------------------
    if (arguments.size() != 2)
        return 0;
    //-------------------------------------------------------
    password = arguments[1];
    //-------------------------------------------------------
    return 1;
}

void Command::handle_PASS_command(Server &o_server, const std::string& command, int clientFd) {
    std::string                         password;
    size_t                              message_length;
    ssize_t                             bytes_sent;
    std::map<int, client>::iterator     itClient;
    char                                hostname[255];
    struct sockaddr_in                  addr;
    socklen_t                           addr_len;
    std::string                         ipAddress;


    //-----------------------------------------------------------------------------------------------
    ipAddress = inet_ntoa(addr.sin_addr);
    addr_len = sizeof(addr);
    getpeername(clientFd, (struct sockaddr *)&addr, &addr_len);
    gethostname(hostname, 255);
    //-----------------------------------------------------------------------------------------------

    message_length = password.length();
    if (!splitPASS(command, password)) {
        password = " 461 PASS :Not enough parameters.\r\n";    
        message_length = password.length();
        bytes_sent = send(clientFd, password.c_str(), message_length, 0);
        return; 
    }

    // Vérifie si le client est déjà connecté
    itClient = o_server.clientList.find(clientFd);
    if (itClient != o_server.clientList.end() && \
            itClient->second.getPassValidated() && \
            itClient->second.getNicknameValidated() && \
            itClient->second.get_realname() != "") {
        password = "<- :127.0.0.1 462 PASS :You may not reregister.\r\n";    
        message_length = password.length();
        bytes_sent = send(clientFd, password.c_str(), message_length, 0);
        return; 
    }

    // Vérifie le mot de passe
    if (password != o_server.get_password()) {
        password = "<- :127.0.0.1 464 PASS :Password incorrect.\r\n";    
        message_length = password.length();
        bytes_sent = send(clientFd, password.c_str(), message_length, 0);
        return; 
    }

    // Valide le mot de passe
    if (itClient == o_server.clientList.end()) {
        o_server.clientList[clientFd] = client();
        itClient = o_server.clientList.find(clientFd);
    }
    itClient->second.setPassValidated(true);
}

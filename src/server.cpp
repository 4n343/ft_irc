#include "../include/server.hpp"
#include "../include/command.hpp"
bool Server::signal = false;

Server::Server(int port, std::string password) : port(port), password(password) {
    std::string irs_server = 
        "╦╦═╗╔═╗  ╔═╗╔═╗╦═╗╦  ╦╔═╗╦═╗\n"
        "║╠╦╝║    ╚═╗║╣ ╠╦╝╚╗╔╝║╣ ╠╦╝\n"
        "╩╩╚═╚═╝  ╚═╝╚═╝╩╚═ ╚╝ ╚═╝╩╚═..";
    std::cout << irs_server << "PORT:" << port << std::endl;
}

Server::~Server() {
	if (this->fd_socket != -1)
		close(this->fd_socket);
}
//-----------------------------------------------
void Server::SignalHandler(int signum) {
    (void)signum;
    std::cout << std::endl << "Signal Received!" << std::endl;
    Server::signal = true; // Met à jour l'indicateur pour arrêter le serveur
}

void Server::set_port(int port) {
	this->port = port;
}

void Server::set_password(std::string password) {
	this->password = password;
}
//-----------------------------------------------

std::string Server::get_password() const {
	return this->password;
}

int Server::get_port() const {
    return this->port;
}
//-----------------------------------------------
void Server::declarerreur(int flag) {
	if (flag < 0) {
		std::cout << "Socket() failed: " << strerror(errno) << '\n';
		exit(EXIT_FAILURE);
	}

    else
		return ;
}

void Server::create_socket() {
	int	opt = 1;

	fd_socket = socket(AF_INET, SOCK_STREAM, 0); // AF_INET pour IPv4 et SOCK_STREAM pour TCP
	declarerreur(fd_socket);
	ser = setsockopt(fd_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)); // Permettre la réutilisation de l'adresse et du port
	declarerreur(ser);
	ser = fcntl(fd_socket, F_SETFL, O_NONBLOCK); // Mettre le socket en mode non bloquant
	declarerreur(ser);
}

void Server::bind_listen_socket() {
    server_address.sin_family = AF_INET; // Famille d'adresses Internet IPv4
    server_address.sin_addr.s_addr = INADDR_ANY; // Écoute sur toutes les interfaces disponibles
    server_address.sin_port = htons(port); // pour "host to network short"  
	ser = bind(fd_socket, (struct sockaddr *)&server_address, sizeof(server_address)); // Lier la socket au port
	ser = listen(fd_socket, 17); // Commencer à écouter
	declarerreur(ser);
	for (size_t i = 0; i < fds.size(); ++i) {
        fds[i].fd = -1;
        fds[i].events = 0;
        fds[i].revents = 0;
    }
}

void Server::disconnect_client(int indexI) {
    std::cout << "Client " << this->fds[indexI].fd << " disconnected." << std::endl;

    // Fermer la connexion et supprimer le client
    close(this->fds[indexI].fd);
    this->clientList.erase(this->fds[indexI].fd);
    message_accumulator.clear(); // Assure-toi de vider le buffer à la déconnexion

    // Supprimer l'entrée du tableau `fds`
    this->fds.erase(this->fds.begin() + indexI);
    this->number_fds--;
}


void Server::start_server(Server &o_server) {
    this->create_socket(); // Step 1: Create socket
    this->bind_listen_socket(); // Step 2: Bind socket and start listening

    this->number_fds = 1;
    this->fds.resize(1);
    this->fds[0].fd = fd_socket;
    this->fds[0].events = POLLIN;
    this->lenadress = sizeof(this->address);

    while (!Server::signal) {
        int activity = poll(this->fds.data(), this->number_fds, -1);
        if (activity < 0) {
            std::cerr << "ERROR: Polling failed." << std::endl;
            continue;
        }

        for (int indexI = 0; indexI < this->number_fds; ++indexI) {
            if (this->fds[indexI].revents == 0)
                continue;

            if (this->fds[indexI].fd == this->fd_socket) {
                int new_socket = accept(this->fd_socket, (struct sockaddr *)&this->address, &this->lenadress);
                if (new_socket < 0) {
                    std::cerr << "ERROR: Accepting connection failed: " << strerror(errno) << std::endl;
                    continue;
                }
                pollfd new_fd = {new_socket, POLLIN, 0};
                this->fds.push_back(new_fd);
                this->number_fds++;
                std::cout << "<- New client connected." << std::endl;
            } else {
                if (!rcv_message(o_server, indexI)) {
                    disconnect_client(indexI);
                    indexI--; // Decrement indexI to avoid skipping any client
                }
            }

            if (this->fds[indexI].revents & POLLERR) {
                std::cout << "Client " << this->fds[indexI].fd << " disconnected due to error." << std::endl;
                disconnect_client(indexI);
                indexI--; // Decrement indexI after removing client
            }
        }
    }
}

bool Server::rcv_message(Server &o_server, int indexI) {
    char buffer[1024];
    int valread = recv(this->fds[indexI].fd, buffer, sizeof(buffer), 0);
    
    if (valread < 0) {
        if (errno != EWOULDBLOCK) {
            this->clientList.erase(this->fds[indexI].fd);
            std::cout << "Client " << this->fds[indexI].fd << " disconnected." << std::endl;
            return false;
        }
    } else if (valread == 0) {
        this->cnx = true;
        message_accumulator.clear();
        return false;
    }

    buffer[valread] = '\0';
    message_accumulator[this->fds[indexI].fd] += buffer;

    size_t pos;
    while ((pos = message_accumulator[this->fds[indexI].fd].find("\n")) != std::string::npos) {
        std::string message = message_accumulator[this->fds[indexI].fd].substr(0, pos);
        message_accumulator[this->fds[indexI].fd].erase(0, pos + 1);

        if (!message.empty() && message.back() == '\r') {
            message.pop_back();
        }

        std::cout << "Message received: " << message << std::endl;

        if (message.empty()) {
            std::cout << "Enter command" << std::endl;
            continue;
        }
    	if(!message.compare(0, 4, "PASS") || !message.compare(0, 4, "pass"))
    	  Command::handle_PASS_command(o_server, message, this->fds[indexI].fd);
		else if (!message.compare(0, 4, "NICK") || !message.compare(0, 4, "nick"))
			Command::handle_NICK_command(o_server, message, this->fds[indexI].fd);	
    	else if (!message.compare(0, 4, "USER") || !message.compare(0, 4, "user"))
			Command::handle_USER_command(o_server, message, this->fds[indexI].fd);
    	else if (!message.compare(0, 4, "JOIN") || !message.compare(0, 4, "join"))
    	    Command::handle_JOIN_command(o_server, message, this->fds[indexI].fd);
    	else if (!message.compare(0, 4, "KICK") || !message.compare(0, 4, "kick"))
    	    Command::handle_KICK_command(o_server, message, this->fds[indexI].fd);
    	else if (!message.compare(0, 6, "INVITE") || !message.compare(0, 6, "invite"))
    	    Command::handle_INVITE_command(o_server, message, this->fds[indexI].fd);
    	else if (!message.compare(0, 5, "TOPIC") || !message.compare(0, 5, "topic"))
    	    Command::handle_TOPIC_command(o_server, message, this->fds[indexI].fd);
    	else if (!message.compare(0, 4, "MODE") || !message.compare(0, 4, "mode"))
    	    Command::handle_MODE_command(o_server, message, this->fds[indexI].fd);
		else if (!message.compare(0, 4, "QUIT") || !message.compare(0, 4, "quit"))
			Command::handle_QUIT_command(o_server, this->fds[indexI].fd);
		else if (!message.compare(0, 7, "PRIVMSG") || !message.compare(0, 7, "privmsg"))
    	    Command::handle_PRIVMSG_command(o_server, message, this->fds[indexI].fd);
	}
    return true;
}

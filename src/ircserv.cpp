#include "../include/server.hpp"


bool is_number(const std::string& str) {
    for (std::string::size_type index = 0; index < str.length(); ++index) {
        if (!std::isdigit(str[index]))
            return false;
    }
    return true;
}

bool check_password(const std::string& password) {
	for (std::string::size_type index = 0; index < password.length(); ++index) {
        if (!std::isalnum(password[index]))
            return false;
    }
    return true;
}

void check_arguments(const std::string& port, const std::string& password) {
    int mport = 0;

    if (!is_number(port)) {
        std::cerr << "ERROR: Port must be a number.";
        exit(EXIT_FAILURE);
    }
    if (!check_password(password) || password.empty() || port == "0" || password == "0" || password == " ") {
        std::cerr << "ERROR: Both port and password must be provided.";
        exit(EXIT_FAILURE);
    }
    try {
        mport =  std::atoi(port.c_str());
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "ERROR: Port must be a valid number.";
        exit(EXIT_FAILURE);
    }
    catch (const std::out_of_range& e) {
        std::cerr << "ERROR: Port number is out of range.";
        exit(EXIT_FAILURE);
    }
    if (mport <= 1024 || mport >= 65535) {
        std::cerr << "ERROR: Port number must be between 1024 and 65535.";
        exit(EXIT_FAILURE);
    }
}

void envMessage(int fd, const std::string& message) {
    size_t message_length = message.length();
	ssize_t bytes_sent;
	bytes_sent = send(fd, message.c_str(), message_length, 0);
    if (bytes_sent == -1) {
        std::cerr << "";
        return ;
    }
}

int main(int argc, char **argv) {
    std::string port, password;

    if (argc != 3) {
        std::cerr << "ERROR: You must enter exactly 3 arguments.";
        exit(EXIT_FAILURE);
    }

    check_arguments((port = argv[1]), (password = argv[2]));
    try {
		std::signal(SIGINT, Server::SignalHandler);
        std::signal(SIGQUIT, Server::SignalHandler);
		Server o_server(std::atoi(port.c_str()), password);
        o_server.start_server(o_server);
    } catch (const std::exception& e) {
        std::cerr << "ERROR: ;" << e.what() << std::endl;
        exit(EXIT_FAILURE);
    }
    return 0;
}
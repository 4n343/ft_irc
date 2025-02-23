#include "../include/client.hpp"

client::client() : nick(""), user(""), realname(""), ip(""), clientfd(0), flag(false), Log(false),Auth(false), isChanged(false) {}
client::~client() {}
client &client::operator=(const client &rhs)
{
	this->nick = rhs.getNickname();
	this->user = rhs.get_user();
	this->realname = rhs.get_realname();
	this->ip = rhs.get_ip();
	this->clientfd = rhs.get_clientfd();
	this->flag = rhs.get_flag();
	this->Log = rhs.get_Log();
	pass_validated = rhs.pass_validated;
    nick_validated = rhs.nick_validated;
	return (*this);
}
void client::setNickname(std::string nick) {
	this->nick = nick;
}
void client::set_user(std::string user) {
	this->user = user;
}
void client::set_realname(std::string realname) {
	this->realname = realname;
}
void client::set_ip(std::string ip) {
	this->ip = ip;
}
void client::set_clientfd(int clientfd) {
	this->clientfd = clientfd;
}
void client::set_flag(bool flag) {
	this->flag = flag;
}
void client::set_Log(bool Log) {
	this->Log = Log;
}
std::string client::getNickname() const {
	return this->nick;
}
std::string client::get_user() const {
	return this->user;
}
std::string client::get_realname() const {
	return this->realname;
}
std::string client::get_ip() const {
	return this->ip;
}
int client::get_clientfd() const {
	return this->clientfd;
}
bool client::get_flag() const {
	return this->flag;
}
bool client::get_Log() const {
	return this->Log;
}
std::ostream& operator<< (std::ostream& os, const client& client) {
	os << client.getNickname();
	return (os);
}
bool client::operator==(const client &rhs) {
	if (rhs.get_clientfd() == this->get_clientfd())
		return (true);
	return (false);
}

#include "Client.hpp"

Client::Client(int fd)
{ 
    this->fd = fd;
    this->authenticated = false;
    this->registered = false;
}

Client::~Client() {}

Client &Client::operator=(const Client &other)
{
    if (this != &other)
        fd = other.fd;
    return (*this);
}

const int Client::getFd() const { return (fd); }

const string Client::getNickname() const { return (nickname); }

string &Client::getBuff() { return (buff); }

const string Client::getUsername() const { return (user_name); }
const string Client::getRealname() const { return (real_name); }

void Client::setNickname(string nickname) { this->nickname = nickname; }

void Client::setBuff(string buff) { this->buff = buff; }


void Client::setUser(string username) { user_name = username;}
void Client::setRealname(string realName) { real_name = realName;}
bool Client::isAuthenticated() { return (authenticated); }
bool Client::isRegistered() { return (registered); }
void Client::setAuthenticated() { authenticated = true; }
void Client::setRegistered() { registered = true; }
bool Client::hasNick() const { return !nickname.empty(); }
bool Client::hasUser() const { return !user_name.empty(); }
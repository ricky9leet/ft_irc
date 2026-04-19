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

void Client::setNickname(string nickname) { this->nickname = nickname; }

void Client::setBuff(string buff) { this->buff = buff; }

bool Client::isAuthenticated() { return (authenticated); }
bool Client::isRegistered() { return (registered); }
void Client::setAuthenticated() { authenticated = true; }
void Client::setRegistered() { registered = true; }
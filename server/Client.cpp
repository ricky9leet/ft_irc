#include "Client.hpp"

Client::Client()
{
    this->fd = -1;
    this->authenticated = false;
    this->registered = false;
}

Client::Client(int fd)
{ 
    this->fd = fd;
    this->authenticated = false;
    this->registered = false;
    cout << "CLient constructor called" << endl;
}

Client::Client(int fd, string nickname, string realname, string username)
{
    this->fd = fd;
    this->nickname = nickname;
    this->real_name = real_name;
    this->user_name = username;
    this->authenticated = true;
    this->registered = true;
}

Client::~Client() {}

Client &Client::operator=(const Client &other)
{
    if (this != &other)
    {
        fd = other.fd;
        nickname = other.nickname;
        real_name = other.real_name;
        user_name = other.user_name;
        buff = other.buff;
        authenticated = other.authenticated;
        registered = other.registered;
    }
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

// added this functions to build prefix which is necessary for replies
void Client::setHostname(string host) { hostname = host; }

string Client::getPrefix() const
{
    return (nickname + "!" + user_name + "@" + hostname);
}
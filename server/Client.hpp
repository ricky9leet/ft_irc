#pragma once

#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class Client {
    protected:
        int fd;
        string nickname;
        string real_name;
        string user_name;
        string buff;
        string hostname;
        bool authenticated;
        bool registered;
        Client(int fd, string nickname, string realname, string username);
    public:
        Client(int fd);
        Client();
        ~Client();
        Client &operator=(const Client &other);

        //getters/setters
        const int getFd() const;
        const string getNickname() const;
        const string getUsername() const;
        const string getRealname() const;
        string &getBuff() ;
        void setUser(string username);
        void setRealname(string realName);
        void setNickname(string nickname);
        void setBuff(string buff);
        bool isAuthenticated();
        bool isRegistered();
        void setAuthenticated();
        void setRegistered();
        bool hasNick() const;
        bool hasUser() const;

        // added this functions to build prefix which is necessary for replies
        string getPrefix() const;
        void setHostname(string host);
};
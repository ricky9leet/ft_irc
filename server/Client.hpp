#pragma once

#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class Client {
    private:
        int fd;
        string nickname;
        string real_name;
        string user_name;
        string password;
        string buff;
        bool authenticated;
        bool registered;
    public:
        Client(int fd);
        Client(){};
        ~Client();
        Client &operator=(const Client &other);

        //getters/setters
        const int getFd() const;
        const string getNickname() const;
        string &getBuff() ;
        void setNickname(string nickaname);
        void setBuff(string nickaname);
        bool isAuthenticated();
        bool isRegistered();
        void setAuthenticated();
        void setRegistered();
};
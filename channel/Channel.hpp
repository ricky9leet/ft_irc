#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <string>
#include <map>
#include <sys/socket.h>
#include <sstream>

class Client;

class Channel
{
private:
    std::string _name;
    std::map<int, Client> _clients;
    std::map<int, Client> _operators;
    std::map<int, Client*> _invitedClients;


    std::string topic;
    std::string key;
    bool topicRestricted;
    int members;
    int userLimit;
    
public:
    Channel(const std::string& name);
    Channel() {}
    bool isInviteOnly;

    const std::string& getName() const;

    void addClient(Client& client);
    void removeClient(int fd);
    void removeOperator(int fd);

    bool hasClient(int fd) const;

    void addOperator(Client& client);
    bool isOperator(int fd) const;

    void broadcast(const std::string& message, int senderFd);

    std::string getTopic() const;
    void setTopic(std::string &tpc);
    void setInviteOnly(bool sign);
    bool isTopicRestricted() const;
    void setTopicRestriction(bool sign);
    std::string getModesString() const;
    void setKey(const std::string &pass);
    void setLimit(int l);
    bool getisInviteOnly() const;
    bool hasKey() const;
    const std::string& getKey() const;

    void addInvitedClient(Client* client);
    bool isInvited(int fd) const;
    void removeInvitedClient(int fd);
    void setmembers(int check);
    int getuserlitmit() const;
    int getmembers() const;

};

#endif
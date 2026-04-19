#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <string>
#include <map>
#include <sys/socket.h>
class Client;

class Channel
{
private:
    std::string _name;
    std::map<int, Client> _clients;
    std::map<int, Client> _operators;
    std::map<int, Client*> _invitedClients;


    std::string topic;
    bool topicRestricted;
    bool isInviteOnly;

public:
    Channel(const std::string& name);

    const std::string& getName() const;

    void addClient(Client& client);
    void removeClient(int fd);

    bool hasClient(int fd) const;

    void addOperator(Client& client);
    bool isOperator(int fd) const;

    void broadcast(const std::string& message, int senderFd);

    std::string getTopic() const;
    void setTopic(std::string &tpc);
    bool isTopicRestricted() const;
    std::string getModesString() const;

     void addInvitedClient(Client* client);
    bool isInvited(int fd) const;
    void removeInvitedClient(int fd);

};

#endif
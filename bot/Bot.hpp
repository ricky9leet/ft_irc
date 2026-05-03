#pragma once

#include "../server/Client.hpp"
#include <ctime>
#include <cstdlib>
#include <signal.h>
#include <string>

using namespace std;

class Bot : public Client {
private:
    string host;
    int port;
    string password;
    string channel;
    string buffer;
    bool joined;
    
public:
    Bot(string host, string port, string pass, string nick, string channel);
    ~Bot();
    void run();
    
    bool is_bot_command(const string& msg) const;
    void process_command(const string& sender, const string& target,
        const string& command);
    void send_to_target(const string& target, const string& message);

    void handleHelp(const string& target);
    void handleTime(const string& target);
    void handleEcho(const string& target, const string& args);
    void handleUsers(const string& target);
    void handleInfo(const string& target, const string& nick);
    void handlePing(const string& target);

private:
    void connect_to_server();
    void sendToServer(const string& line);
    void register_bot();
    void parse_line(const string& line);
    string extract_nick(const string& prefix) const;
};
#include "Bot.hpp"
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cstring>

Bot::Bot(string host, string port, string pass,
         string nick, string channel)
    : Client(-1, nick, nick + "_name", nick + "_user")
{
    this->host = host;
    this->port = atoi(port.c_str());
    if (this->port <= 0 || this->port > 65535)
        throw runtime_error("port: invalid port");
    this->password = pass;
    this->channel = channel;
    this->joined = false;
    cout << "Bot created with nick: " << nick << endl;
}

Bot::~Bot()
{
    if (fd >= 0)
        close(fd);
    cout << "Bot shutting down..." << endl;
}

bool Bot::is_bot_command(const string &msg) const { return !msg.empty() && msg[0] == '!'; }

void Bot::connect_to_server()
{
    struct addrinfo hints = {};
    struct addrinfo *result;
    ostringstream port_ss;
    port_ss << port;

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(host.c_str(), port_ss.str().c_str(), &hints, &result) != 0)
        throw runtime_error("getaddrinfo failed");

    fd = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (fd < 0)
    {
        freeaddrinfo(result);
        throw runtime_error("socket creation failed");
    }

    if (connect(fd, result->ai_addr, result->ai_addrlen) < 0)
    {
        freeaddrinfo(result);
        close(fd);
        fd = -1;
        throw runtime_error("connect failed");
    }
    freeaddrinfo(result);
}

void Bot::sendToServer(const string &line)
{
    string out = line + "\r\n";
    if (send(fd, out.c_str(), out.size(), 0) < 0)
        throw runtime_error("send failed");
}

void Bot::register_bot()
{
    sendToServer("PASS " + password);
    sendToServer("NICK " + getNickname());
    sendToServer("USER bot 0 * :IRC Bot");
}

void Bot::run()
{
    char buff[1024];

    connect_to_server();
    register_bot();
    while (true)
    {
        int bytes = recv(fd, buff, sizeof(buff), 0);
        if (bytes <= 0)
            break;
        buffer.append(buff, bytes);

        size_t pos;
        while ((pos = buffer.find("\r\n")) != string::npos)
        {
            string line = buffer.substr(0, pos);
            buffer.erase(0, pos + 2);
            parse_line(line);
        }
    }
}

string Bot::extract_nick(const string &prefix) const
{
    size_t bang = prefix.find('!');
    if (bang == string::npos)
        return prefix;
    return prefix.substr(0, bang);
}

void Bot::parse_line(const string &line)
{
    cout << "[BOT] << " << line << endl;

    if (line.empty())
        return;

    if (line.compare(0, 6, "PING :") == 0)
        sendToServer("PONG :" + line.substr(6));
    else
    {
        istringstream iss(line);
        string prefix, cmd, target, message;

        if (line[0] == ':')
            iss >> prefix;

        iss >> cmd;
        if (cmd.empty())
            return;

        if (!prefix.empty() && prefix[0] == ':')
            prefix.erase(0, 1);

        if (cmd == "001" && !joined)
        {
            sendToServer("JOIN " + channel);
            joined = true;
            return;
        }

        if (cmd != "PRIVMSG")
            return;

        iss >> target;
        if (target.empty())
            return;

        getline(iss, message);
        if (!message.empty() && message[0] == ' ')
            message.erase(0, 1);
        if (!message.empty() && message[0] == ':')
            message.erase(0, 1);

        if (!is_bot_command(message))
            return;

        string sender = extract_nick(prefix);
        string reply_target = (target == getNickname()) ? sender : target;

        process_command(sender, reply_target, message);
    }
}

void Bot::send_to_target(const string &target, const string &message)
{
    sendToServer("PRIVMSG " + target + " :" + message);
}

void Bot::process_command(const string &sender, const string &target,
                          const string &command)
{
    (void)sender;
    if (command.empty() || command[0] != '!')
        return;

    size_t space_pos = command.find(' ');
    string cmd_name = command.substr(1, space_pos != string::npos ? space_pos - 1 : string::npos);
    string args = (space_pos != string::npos) ? command.substr(space_pos + 1) : "";

    if (cmd_name == "help")
        handleHelp(target);
    else if (cmd_name == "time")
        handleTime(target);
    else if (cmd_name == "echo")
        handleEcho(target, args);
    else if (cmd_name == "users")
        handleUsers(target);
    else if (cmd_name == "info")
        handleInfo(target, args);
    else if (cmd_name == "ping")
        handlePing(target);
    else
        send_to_target(target, "Unknown command: " + cmd_name + ". Type !help for available commands.");
}

void Bot::handleHelp(const string &target)
{
    send_to_target(target, "Commands: !help, !time, !echo <text>, !users, !info <nick>, !ping");
}

void Bot::handleTime(const string &target)
{
    time_t now = time(NULL);
    struct tm *timeinfo = localtime(&now);

    char time_buf[100];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", timeinfo);
    send_to_target(target, "Current server time: " + string(time_buf));
}

void Bot::handleEcho(const string &target, const string &args)
{
    if (args.empty())
    {
        send_to_target(target, "Usage: !echo <text>");
        return;
    }
    send_to_target(target, "Echo: " + args);
}

void Bot::handleUsers(const string &target)
{
    send_to_target(target, "Use /NAMES to list users in the channel.");
}

void Bot::handleInfo(const string &target, const string &nick)
{
    if (nick.empty())
    {
        send_to_target(target, "Usage: !info <nick>");
        return;
    }
    send_to_target(target, "External bot cannot query user profiles directly in this server version.");
}

void Bot::handlePing(const string &target)
{
    send_to_target(target, "Pong!");
}

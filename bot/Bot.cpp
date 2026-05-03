#include "Bot.hpp"

Bot::Bot(string host, string port, string pass,
         string nick, string channel)
    : Client(-1, nick, nick + "_name", nick + "_user")
{
    this->host = host;
    this->port = atoi(port.c_str());
    if (this->port <= 0 || this->port > 65535)
        throw runtime_error("port: invalid port");
    this->password = pass;
    this->channel = "#" + channel;
    this->joined = false;
    cout << "Bot created with nick: " << nick << endl;
    //jokes init
    jokes.push_back("Wahed mcha ltbib, gal lih: doctor kanhlem kol lila b lmakla. Gal lih: ghir n3ess chba3an.");
    jokes.push_back("Wahed swlato mo: wach qriti? Gal liha: qrit message dyalk f WhatsApp.");
    jokes.push_back("Ostad swel tlemid: chno asra3 haja f l3alam? Gal lih: connexion");
    jokes.push_back("Wahed bkhil tah lih derhem, bqa kay9elleb 3lih hta l9a nsso.");
    jokes.push_back("Wahed dkhel l9hwa wgalihom 3ndkom wifi? Galo lih: 3ndna atay.");
    jokes.push_back("Wahed n3ssan f lkhedma, ja lmodir gal lih: chno katdir? Gal lih: kandlem b lmoustaqbal dyal charika.");
    jokes.push_back("Wahed swlato mrato: wach baqi kathbni? Gal liha: ila kan daw cha3el ah, ila jat facture la.");
    jokes.push_back("Wahed mcha ychri sa3a, gal lih molhanot: shhal f lwe9t? Gal lih: ila kont kan3ref ma njich nchriha.");
    jokes.push_back("Wahed dar regime, n9es ghir men sber.");
    jokes.push_back("Wahed gal lsahbo: 3ndi dikra 9wiya bzzaf. Gal lih: menin? Gal lih: nsit.");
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
    struct hostent *hst;

    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) throw runtime_error("socket: can't create socket");

    if (fcntl(fd, F_SETFL, O_NONBLOCK) < 0)
        throw runtime_error("fcntl: can't set non blocking mode");

    struct sockaddr_in sa = {};
    sa.sin_family = AF_INET;
    sa.sin_port = htons(port);

    if (!(hst = gethostbyname(host.c_str())))
        throw runtime_error("gethostbyname: lookup failed");
    memcpy(&sa.sin_addr, hst->h_addr_list[0], hst->h_length);

    if (connect(fd, (struct sockaddr*)&sa, sizeof(sa)) < 0)
        throw runtime_error("connect: can't connect");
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
        {
            cout << "Server Disconnected..." << endl;
            break;
        }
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
        return sendToServer("PONG :" + line.substr(6));
    
    istringstream iss(line);
    string prefix, cmd, target, message, sender, reply_target;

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

    sender = extract_nick(prefix);
    reply_target = (target == getNickname()) ? sender : target;

    process_command(reply_target, message);
}

void Bot::send_to_target(const string &target, const string &message)
{
    sendToServer("PRIVMSG " + target + " :" + message);
}

void Bot::process_command(const string &target,
                          const string &command)
{
    if (command.empty() || command[0] != '!')
        return;

    size_t space_pos = command.find(' ');
    string cmd_name = command.substr(1, space_pos != string::npos ? space_pos - 1 : string::npos);
    string args = (space_pos != string::npos) ? command.substr(space_pos + 1) : "";

    if (cmd_name == "help")
        handleHelp(target);
    else if (cmd_name == "time")
        handleTime(target);
    else if (cmd_name == "info")
        handleInfo(target, args);
    else if (cmd_name == "ping")
        handlePing(target);
    else if (cmd_name == "joke")
        handleJoke(target);
    else
        send_to_target(target, "Unknown command: " + cmd_name + ". Type !help for available commands.");
}

void Bot::handleHelp(const string &target)
{
    send_to_target(target, "Commands: !help, !time, !info <nick>, !ping");
}

void Bot::handleJoke(const string &target)
{
    send_to_target(target, jokes[std::rand() % 10]);
}

void Bot::handleTime(const string &target)
{
    time_t now = time(NULL);
    cout << now << endl;
    struct tm *timeinfo = localtime(&now);

    char time_buf[100];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", timeinfo);
    send_to_target(target, "Current server time: " + string(time_buf));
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

#pragma once

#include <map>
#include <algorithm>
#include <vector>
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <cstdlib>
#include <unistd.h>
#include "Client.hpp"
#include <errno.h>
#include <poll.h>
#include <sstream>
#include <limits>
#include <limits.h>
#include "../channel/Channel.hpp"
#include "../JOIN/join.hpp"

using namespace std;

class Server {
	private:
		int	listen_fd;
		int	port;
		string  password;
		map<int, Client> clients;
		std::vector<struct pollfd> poll_fds;
		std::map<std::string, Channel>_channels;

	public:
		Server(string port, string password);
		~Server();
		void    run();
		void	init();
		void	acceptClient(vector<pollfd>& fds);
		void    handleClient(int fd);
		void	removeClient(int fd);
		void	parseCommand(int fd, const std::string& line);
		void	joinCommand(Client& client, const std::vector<std::string>& tokens);
		void 	inviteCommand(Client& client, const std::vector<std::string>& tokens);
		void	kickCommand(Client& client, const std::vector<std::string>& tokens);



		void handleprvmsg(int fd, std::vector<std::string> &param, std::string &line);
		void handleTopic(int fd, std::vector<std::string> &param, std::string &fullmsg);
		
		Client *getClientByNick(const std::string &nick);

};
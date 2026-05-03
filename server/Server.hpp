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
#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include "../channel/Channel.hpp"
#include "../join/join.hpp"

using namespace std;

class Server {
	private:
		int	listen_fd;
		int	port;
		string  password;
		map<int, Client> clients;
		std::vector<struct pollfd> poll_fds;
		std::map<std::string, Channel> _channels;
	protected:
		void	handlePASS(int fd, vector<string> &cmd);
		void	handleNICK(int fd, vector<string> &cmd);
		void	handleUSER(int fd, vector<string> &cmd);
		void	handlePING(int fd, vector<string> &cmd);
		void	handleQUIT(int fd, vector<string> &cmd);
		void	handleWHOIS(int fd, vector<string> &cmd);
	public:
		Server(string port, string password);
		~Server();
		void    run();
		void	init();
		// /connect localhost 8080 ahmed mike
		void	acceptClient(vector<pollfd>& fds);
		void    handleClient(int fd);
		void	removeClient(int fd);
		void	executeCommand(int fd, vector<string> &cmd, string line);
		void	parseCommand(int fd, const std::string& line);
		static void	sendToClient(int fd, std::string msg);
	

		//hnemass/ali
		void	joinCommand(Client& client, const std::vector<std::string>& tokens);
		void 	inviteCommand(Client& client, const std::vector<std::string>& tokens);
		void	kickCommand(Client& client, const std::vector<std::string>& tokens);
		void	joinSingleChannel(Client& client,const std::string& channelName,const std::string& key);



		void handleprvmsg(int fd, std::vector<std::string> &param);
		void handleTopic(int fd, std::vector<std::string> &param);
		void handleMode(int fd, std::vector<std::string> &param);
		
		Client *getClientByNick(const std::string &nick);
		std::string splitMsg(std::string &line);

		// added this functions to build prefix which is necessary for replies
		string getPrefix(int fd) const;
};
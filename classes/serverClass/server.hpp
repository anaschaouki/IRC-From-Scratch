#pragma once

#include "../../irc.hpp"

class Server
{
	private:
    	int							listenSocket_;		// master socket
    	std::string					serverPass_;		// server password
    	struct sockaddr_in			*serverIp_;			// struct for server address
		char						hostname_[256];
    	std::vector<struct pollfd>	fdList_; 			// for poll
	public:
    	Server();
    	Server(std::string password, char *port);
    	~Server();
    	int							GetListenSocket();
		std::string					GetServerPass();
		sockaddr_in					*GetServerIp();
		std::vector<struct pollfd>	&GetFdList();
		std::string					GetHostname();
		void						SetListenSocket(int listenSocket);
		void						SetServerPass(std::string serverPass);
		void						SetFdList(struct pollfd &newClient);
		void						RemoveFd(int index);
};
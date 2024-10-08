#pragma once

#include "../../irc.hpp"

class ServerInfo
{
	private:
    	int							listenSocket_;                   // master socket
    	std::string					serverPass_;            // server password
    	struct sockaddr_in			*serverIp_;       // struct for server address
    	char				 		buffer_[1024];                  // buffer to store the recieved data
		char						hostname_[256];
	public:
    	ServerInfo();
    	ServerInfo(std::string password, char *port);
    	~ServerInfo();
    	std::vector<struct pollfd>	fdList_; // for poll
    	int							getListenSocket();
		std::string					getServerPass();
		sockaddr_in					*getServerIp();
		char						*getBuffer();
		std::vector<struct pollfd>	&getFdList();
		std::string					GetHostname();
		void						setListenSocket(int listen_socket);
		void						setServerPass(std::string server_pass);
		void						setFdList(struct pollfd &new_client);
		void						removeFd(int index);
};
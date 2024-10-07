#pragma once

#include "../../irc.hpp"

class ServerInfo
{
	private:
    	int							ListenSocket;                   // master socket
    	std::string					server_pass;            // server password
    	const char					*greetings_message;     // the only fans greetings message
    	struct sockaddr_in			*ServerIp;       // struct for server address
    	char				 		Buffer[1024];                  // buffer to store the recieved data
		char						hostname_[256];
    	std::vector<struct pollfd>	fd_list; // for poll
	public:
    	ServerInfo();
    	ServerInfo(std::string password, char *port);
    	~ServerInfo();
    	int							getListenSocket();
		std::string					getServerPass();
		const char					*getGreetingsMessage();
		sockaddr_in					*getServerIp();
		char						*getBuffer();
		std::vector<struct pollfd>	getFdList();
		std::string					GetHostname();
		void						setListenSocket(int listen_socket);
		void						setServerPass(std::string server_pass);
		void						setGreetingsMessage(const char *message);
		void						setFdList(struct pollfd &new_client);
		void						removeFd(int index);
};
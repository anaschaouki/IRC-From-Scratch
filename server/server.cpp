
#include "../irc.hpp"

int sendGreetingsMsg(ServerInfo &server_info)
{
	ssize_t len = strlen(server_info.greetings_message);
	if (send((server_info.fd_list.end() - 1)->fd, server_info.greetings_message, len, 0) != len)
	{
		std::cerr << "Greeting Message Failed To Send For " << (server_info.fd_list.end() - 2)->fd << " !" << std::endl;
	}
	return 0;
}

//           pass
// scs
// hehe scs :Unknown command
//  pass
int checkClientsActivity(ServerInfo &server_info, std::vector<client_credentials> &clients, std::vector<Channel> &channels)
{
	int status;

	status = 0;
	for (size_t i = 1; i < server_info.fd_list.size(); i++)
	{
		if (server_info.fd_list[i].revents & POLLIN)
		{
			status = recv(server_info.fd_list[i].fd, &server_info.Buffer, 1024, 0);
			if (status == 0)
			{
				std::cout << "Socket number " << server_info.fd_list[i].fd << " disconnected." << std::endl;
				close(server_info.fd_list[i].fd);
				remove_client(server_info.fd_list, clients, i);
			}
			else
			{
				server_info.Buffer[status] = 0;
				if (server_info.Buffer[0] == '\n')
					continue;
				if (try_auth_commands(clients, i, server_info.Buffer, server_info) == 0)
					continue;
				else if (try_commands(channels, clients, clients[i], server_info.Buffer) == 0)
					continue;
			}
		}
	}
	return 0;
}

int initiateServerLoop(ServerInfo &server_info, std::vector<client_credentials> &clients)
{
	int status;
	std::vector<Channel> channels;

	status = 0;
	while (true)
	{
		status = poll(&server_info.fd_list[0], server_info.fd_list.size(), -1);
		if (status == -1 || status == 0)
			perror("poll");
		else if (server_info.fd_list[0].revents & POLLIN)
		{
			add_client(server_info.fd_list, clients, server_info.ListenSocket);
			sendGreetingsMsg(server_info);
		}
		checkClientsActivity(server_info, clients, channels);
	}
}

int launch_server(char **av)
{
	ServerInfo server_info(av[2], av[1]);
	std::vector<client_credentials> client_cred;
	int status = 0;

	if (bind(server_info.ListenSocket, (sockaddr *)server_info.ServerIp, sizeof(*server_info.ServerIp)) == -1)
	{
		std::cout << "Socket Binding Failed !" << std::endl;
		perror("error");
		exit(-1);
	}
	status = listen(server_info.ListenSocket, 200);
	if (status != 0)
	{
		std::cout << "listen Failed !" << std::endl;
		exit(-1);
	}
	client_cred.push_back(server_info.ListenSocket);
	status = initiateServerLoop(server_info, client_cred);
	return (status);
}

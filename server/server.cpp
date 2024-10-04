
#include "../irc.hpp"

int sendGreetingsMsg(ServerInfo &server_info)
{
	ssize_t len = strlen(server_info.getGreetingsMessage());
	if (send((server_info.getFdList().end() - 1)->fd, server_info.getGreetingsMessage(), len, 0) != len)
	{
		std::cerr << "Greeting Message Failed To Send For " << (server_info.getFdList().end() - 2)->fd << " !" << std::endl;
	}
	return 0;
}

//           pass
// scs
// hehe scs :Unknown command
//  pass
int checkClientsActivity(ServerInfo &server_info, std::vector<client_credentials> &clients, std::vector<Channel> &channels)
{
	int	status;
	char	buffer[1024];

	status = 0;
	for (size_t i = 1; i < server_info.getFdList().size(); i++)
	{
		if (server_info.getFdList()[i].revents & POLLIN)
		{
			status = recv(server_info.getFdList()[i].fd, &buffer, 1024, 0);
			if (status == 0)
			{
				std::cout << "Socket number " << server_info.getFdList()[i].fd << " disconnected." << std::endl;
				close(server_info.getFdList()[i].fd);
				remove_client(server_info, clients, i);
			}
			else
			{
				buffer[status] = 0;
				if (buffer[0] == '\n')
					continue;
				if (try_auth_commands(clients, i, buffer, server_info) == 0)
					continue;
				else if (try_commands(channels, clients, clients[i], buffer) == 0)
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
		status = poll(&server_info.getFdList()[0], server_info.getFdList().size(), -1);
		if (status == -1 || status == 0)
			perror("poll");
		else if (server_info.getFdList()[0].revents & POLLIN)
		{
			add_client(server_info, clients, server_info.getListenSocket());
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

	if (bind(server_info.getListenSocket(), (sockaddr *)server_info.getServerIp(), sizeof(*server_info.getServerIp())) == -1)
	{
		std::cout << "Socket Binding Failed !" << std::endl;
		perror("error");
		exit(-1);
	}
	status = listen(server_info.getListenSocket(), 200);
	if (status != 0)
	{
		std::cout << "listen Failed !" << std::endl;
		exit(-1);
	}
	client_cred.push_back(server_info.getListenSocket());
	status = initiateServerLoop(server_info, client_cred);
	return (status);
}

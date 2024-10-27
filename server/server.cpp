
#include "../irc.hpp"

int CheckClientsActivity(Server &server_info, std::vector<Client> &clients, std::vector<Channel> &channels)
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
				RemoveClient(server_info, clients, i);
			}
			else
			{
				buffer[status] = 0;
				if (buffer[0] == '\n')
					continue;
				// std::cout << "laformatik >" << buffer << "<" << std::endl;
				if (TryAuthCommands(clients, i, buffer, server_info) == -1)
					continue;
				else if (TryCommands(channels, clients, clients[i], buffer) == -1)
					continue;
			}
		}
	}
	return 0;
}

int InitiateServerLoop(Server &server_info, std::vector<Client> &clients)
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
			AddClient(server_info, clients, server_info.getListenSocket());
			puts("client added");
		}
		CheckClientsActivity(server_info, clients, channels);
	}
}

int launch_server(char **av)
{
	Server server_info(av[2], av[1]);
	std::vector<Client> client_cred;
	int status = 0;

	if (bind(server_info.getListenSocket(), (sockaddr *)server_info.getServerIp(), sizeof(*server_info.getServerIp())) == -1)
	{
		std::cout << "Socket Binding Failed !" << std::endl;
		perror("error");
		exit(-1);
	}
	status = listen(server_info.getListenSocket(), 128);
	if (status != 0)
	{
		std::cout << "listen Failed !" << std::endl;
		exit(-1);
	}
	client_cred.push_back(server_info.getListenSocket());
	status = InitiateServerLoop(server_info, client_cred);
	return (status);
}

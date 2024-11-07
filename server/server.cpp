#include "../irc.hpp"

int CheckClientsActivity(Server &server, std::vector<Client> &clients, std::vector<Channel> &channels)
{
	int	status;
	char	buffer[1024];

	status = 0;
	for (size_t i = 1; i < server.getFdList().size(); i++)
	{
		if (server.getFdList()[i].revents & POLLIN)
		{
			status = recv(server.getFdList()[i].fd, &buffer, 1024, 0);
			if (status == 0)
			{
				std::cout << "Socket number " << server.getFdList()[i].fd << " disconnected." << std::endl;
				close(server.getFdList()[i].fd);
				RemoveClient(server, clients, i);
			}
			else
			{
				buffer[status] = 0;
				if (buffer[0] == '\n')
					continue;
				if (TryAuthCommands(clients, i, buffer, server) == -1)
					continue;
				else if (TryCommands(channels, clients, clients[i], buffer) == -1)
					continue;
			}
		}
	}
	return 0;
}

int InitiateServerLoop(Server &server, std::vector<Client> &clients)
{
	int status;
	std::vector<Channel> channels;

	status = 0;
	while (true)
	{
		status = poll(&server.getFdList()[0], server.getFdList().size(), -1);
		if (status == -1 || status == 0)
			perror("poll");
		else if (server.getFdList()[0].revents & POLLIN)
		{
			AddClient(server, clients);
			puts("client added");
		}
		CheckClientsActivity(server, clients, channels);
	}
}

int launch_server(char **av)
{
	Server server(av[2], av[1]);
	Client	listenSock(server.getListenSocket());
	std::vector<Client> clients;
	int status = 0;

	if (bind(server.getListenSocket(), (sockaddr *)server.getServerIp(), sizeof(*server.getServerIp())) == -1)
	{
		std::cerr << "Socket Binding Failed !" << std::endl;
		exit(-1);
	}
	status = listen(server.getListenSocket(), 128);
	if (status != 0)
	{
		std::cerr << "listen Failed !" << std::endl;
		exit(-1);
	}
	clients.push_back(listenSock);
	status = InitiateServerLoop(server, clients);
	return (status);
}

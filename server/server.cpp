#include "../irc.hpp"

int CheckForEndOfMessage(std::string buffer)
{
	if (buffer.find('\n') != std::string::npos)
		return TRUE;
	return FALSE;
}

int CheckClientsActivity(Server &server, std::deque<Client> &clients, std::vector<Channel> &channels)
{
	int			status;
	char		buffer[1025];
	std::string command;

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
				RemoveClient(server, clients, channels,  i);
			}
			else if (status < 0)
				std::cerr << "Error: recv failed" << std::endl;
			else
			{
				buffer[status] = 0;
				clients[i].SetCommandBuffer(buffer);
				if (clients[i].GetCommandBuffer().size() > 510)
				{
					clients[i].ClearCommandBuffer();
					return (SendError(clients[i], ERR_INPUTTOOLONG(clients[i].getNickName(), clients[i].GetHostname())));
				}
				if (CheckForEndOfMessage(clients[i].GetCommandBuffer()) == FALSE)
					continue;
				else
				{
					command = clients[i].GetCommandFromBuffer();
					std::cout  << "command >" << command << std::endl;
					std::cout  << "sender >" << clients[i].getNickName() << std::endl;
					if (command[0] == '\n' && command.size() > 1)
						continue;
					if (TryAuthCommands(clients, channels, i, command, server) == -1)
						continue;
					else if (TryCommands(channels, clients, clients[i], command) == -1)
						continue;
				}
			}
		}
	}
	return 0;
}

int InitiateServerLoop(Server &server, std::deque<Client> &clients)
{
	std::vector<Channel> channels;
	int status;

	status = 0;
	while (true)
	{
		status = poll(&server.getFdList()[0], server.getFdList().size(), -1);
		if (status == -1 || status == 0)
			perror("poll");
		else if (server.getFdList()[0].revents & POLLIN)
			AddClient(server, clients);
		CheckClientsActivity(server, clients, channels);
	}
}

int launch_server(char **av)
{
	Server server(av[2], av[1]);
	std::deque<Client> clients;

	if (bind(server.getListenSocket(), (sockaddr *)server.getServerIp(), sizeof(*server.getServerIp())) == -1)
	{
		std::cerr << "Socket Binding Failed !" << std::endl;
		exit(2);
	}
	if (listen(server.getListenSocket(), 128) != 0)
	{
		std::cerr << "listen Failed !" << std::endl;
		exit(2);
	}
	clients.push_back(server.getListenSocket());
	InitiateServerLoop(server, clients);
	return (0);
}

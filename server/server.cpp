#include "../irc.hpp"

int CheckForEndOfMessage(std::string buffer)
{
	if (buffer.find('\n') != std::string::npos)
		return TRUE;
	return FALSE;
}

void	signalHandler(int sig)
{
	(void)sig;
	exit(0);
}

int CheckClientsActivity(Server &server, std::deque<Client*> &clients, std::deque<Channel> &channels)
{
	int			status;
	char		buffer[1025];
	std::string command;

	status = 0;
	for (size_t i = 1; i < server.GetFdList().size(); i++)
	{
		bzero(buffer, 1025);
		if (server.GetFdList()[i].revents & (POLLHUP | POLLNVAL | POLLERR))
			RemoveClient(server, clients, channels,  i);
		else if (server.GetFdList()[i].revents & POLLIN)
		{
			status = recv(server.GetFdList()[i].fd, &buffer, 1024, 0);
			if (status == 0)
				RemoveClient(server, clients, channels,  i);
			else if (status < 0)
				perror("recv");
			else
			{
				clients[i]->SetCommandBuffer(buffer);
				if (clients[i]->GetCommandBuffer().size() > 510)
				{
					clients[i]->ClearCommandBuffer();
					return (SendError(clients[i], ERR_INPUTTOOLONG(clients[i]->getNickName(), clients[i]->GetHostname())));
				}
				if (CheckForEndOfMessage(clients[i]->GetCommandBuffer()) == FALSE)
					continue;
				else
				{
						do
						{
							command.clear();
							command = clients[i]->GetCommandFromBuffer();
							if (!command.empty() && command[0] == '\n' && command.size() > 1)
								continue;
							else if (TryAuthCommands(clients, channels, i, command, server) == -1)
								continue;
							else if (TryCommands(channels, clients, clients[i], command) == -1)
								continue;
						}
						while (!command.empty());
				}
			}
		}
	}
	return 0;
}

int InitiateServerLoop(Server &server, std::deque<Client*> &clients)
{
	std::deque<Channel> channels;
	int status;

	status = 0;
	while (true)
	{
		status = poll(&server.GetFdList()[0], server.GetFdList().size(), 1000);
		if (status == 0)
		{
			std::cout << "timeout" << std::endl;
			continue;
		}
		else if (status < 0)
			perror("Poll");
		else if (server.GetFdList()[0].revents & POLLIN)
			AddClient(server, clients);
		CheckClientsActivity(server, clients, channels);
	}
}

int launch_server(char **av)
{
	Server server(av[2], av[1]);
	std::deque<Client*> clients;
	signal(SIGINT, signalHandler);

	if (bind(server.GetListenSocket(), (sockaddr *)server.GetServerIp(), sizeof(*server.GetServerIp())) == -1)
	{
		perror("Bind");
		exit(2);
	}
	if (listen(server.GetListenSocket(), BACKLOG) != 0)
	{
		perror("Listen");
		exit(2);
	}
	try
	{
		clients.push_back(new Client(server.GetListenSocket()));
	}
	catch(const std::bad_alloc& ba)
	{
		std::cerr << ba.what() << std::endl;
	}
	InitiateServerLoop(server, clients);
	delete clients[0];
	return (0);
}

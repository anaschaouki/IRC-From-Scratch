#include "../irc.hpp"

int CheckForEndOfMessage(std::string buffer)
{
	if (buffer.find('\n') != std::string::npos)
		return TRUE;
	return FALSE;
}

int CheckClientsActivity(Server &server, std::deque<Client*> &clients, std::deque<Channel> &channels)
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
			if (status <= 0)
			{
				std::cout << "Socket number " << server.getFdList()[i].fd << " disconnected." << std::endl;
				RemoveClient(server, clients, channels,  i);
				break;
			}
			else
			{
				buffer[status] = 0;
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
							// std::cout << "size >" << clients.size() << std::endl;
							// for (size_t g =0; g < clients.size(); g++)
							// 	std::cout << clients[g]->getNickName() << " " << clients[g]->GetIpAddr() << std::endl;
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
			break;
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
		status = poll(&server.getFdList()[0], server.getFdList().size(), -1);
		if (status <= 0)
			perror("poll");
		else if (server.getFdList()[0].revents & POLLIN)
			AddClient(server, clients);
		CheckClientsActivity(server, clients, channels);
	}
}

int launch_server(char **av)
{
	Server server(av[2], av[1]);
	std::deque<Client*> clients;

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
	try
	{
		clients.push_back(new Client(server.getListenSocket()));
	}
	catch(const std::bad_alloc& ba)
	{
		std::cerr << ba.what() << '\n';
	}
	InitiateServerLoop(server, clients);
	return (0);
}

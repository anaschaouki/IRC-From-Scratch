
#include "../irc.hpp"

int AddClient(Server &server, std::deque<Client*> &clients)
{
    struct pollfd newClientPollfd;
    struct sockaddr_in *addrInfo = NULL;
	try
	{
    	addrInfo = new sockaddr_in;
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;;
	}
    socklen_t addrSize = sizeof(struct sockaddr_in);
    newClientPollfd.fd = accept(server.GetListenSocket(), (struct sockaddr *)addrInfo, &addrSize);
	if (newClientPollfd.fd == -1)
	{
		delete addrInfo;
		perror("accept");
		return 0;
	}
	if (fcntl(newClientPollfd.fd, F_SETFL, O_NONBLOCK) != 0)
	{
		delete addrInfo;
		close (newClientPollfd.fd);
		perror("fcntl");
		return 0;
	}
    newClientPollfd.events = POLLIN;
    server.SetFdList(newClientPollfd);
	
	Client *client = NULL;
	try
	{
		client = new Client(newClientPollfd.fd);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
		delete addrInfo;
		close(newClientPollfd.fd);
		return 0;
	}
	client->SetIpAddr(addrInfo);
	delete addrInfo;
    clients.push_back(client);
	std::cout << "New client joined the server !" << std::endl;
    return 0;
}

int RemoveClient(Server &server, std::deque<Client*> &clients, std::deque<Channel> &channels, int index)
{
	std::deque<std::string> channelsJoined = clients[index]->GetChannelsJoined();
	size_t	clientIndex = 0;
	
	BroadcastReplyForAll(clients[index], channels,  RPL_QUIT(clients[index]->getNickName(), clients[index]->getUserName(), clients[index]->GetIpAddr()));
	for (size_t i = 0; i < channelsJoined.size();i++)
	{
		for (size_t d = 0; d < channels.size(); d++)
		{
			if (channels[d].GetChannelName() == channelsJoined[i])
			{
				if (SearchForClient(channels[d], clients[index]->getNickName(), clientIndex, MEMBER) == TRUE)
					channels[d].UnsetChannelMember(clientIndex, false);
				else if (SearchForClient(channels[d], clients[index]->getNickName(), clientIndex, MOD) == TRUE)
					channels[d].UnsetChannelModerator(clientIndex, false);
				break;
			}
		}
		clientIndex = 0;
	}
	channels.erase(std::remove_if(channels.begin(), channels.end(), IsEmptyChannel), channels.end());
	close(clients[index]->getFd());
	delete clients[index];
    clients.erase(clients.begin() + index);
    server.RemoveFd(index);
    return 0;
}

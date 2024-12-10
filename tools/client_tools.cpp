
#include "../irc.hpp"

// bascially creating a new client
int AddClient(Server &server, std::deque<Client*> &clients)
{
    struct pollfd newClientPollfd;
    struct sockaddr_in *addrInfo = new sockaddr_in;
    socklen_t addrSize = sizeof(struct sockaddr_in);
	std::cout << "addr size " << addrSize << std::endl;
    newClientPollfd.fd = accept(server.getListenSocket(), (struct sockaddr *)addrInfo, &addrSize);
	if (fcntl(newClientPollfd.fd, O_NONBLOCK, F_SETFL) != 0)
		perror("fcntl");
    newClientPollfd.events = POLLIN;
    server.setFdList(newClientPollfd);

	
	Client *client = NULL;
	try
	{
		client = new Client(newClientPollfd.fd);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;;
	}
	client->SetIpAddr(addrInfo);
	delete addrInfo;
	std::cout << "client initial addr "<< client << std::endl;
    clients.push_back(client);
    return 0;
}

int RemoveClient(Server &server, std::deque<Client*> &clients, std::deque<Channel> &channels, int index)
{
	std::deque<std::string> channelsJoined = clients[index]->GetChannelsJoined();
	size_t	clientIndex = 0;
	
	for (size_t i = 0; i < channelsJoined.size();i++)
	{
		for (size_t d = 0; d < channels.size(); d++)
		{
			if (channels[d].GetChannelName() == channelsJoined[i])
			{
				BroadcastReply(channels[i], clients[index], RPL_QUIT(clients[index]->getNickName(), clients[index]->getUserName(), clients[index]->GetIpAddr()));
				if (SearchForClient(channels[d], clients[index]->getNickName(), clientIndex, MEMBER) == TRUE)
					channels[d].UnsetChannelMember(clientIndex);
				else if (SearchForClient(channels[d], clients[index]->getNickName(), clientIndex, MOD) == TRUE)
					channels[d].UnsetChannelModerator(clientIndex);
				break;
			}
		}
	}
	close(clients[index]->getFd());
	delete clients[index];
    clients.erase(clients.begin() + index);
    server.removeFd(index);
    return 0;
}

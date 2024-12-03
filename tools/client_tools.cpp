
#include "../irc.hpp"

// bascially creating a new client
int AddClient(Server &server, std::deque<Client> &clients)
{
    struct pollfd newClient;
    struct sockaddr_in *addrInfo = new sockaddr_in;
    socklen_t addrSize = sizeof addrInfo;

    newClient.fd = accept(server.getListenSocket(), (struct sockaddr *)addrInfo, &addrSize);
    newClient.events = POLLIN;
    server.setFdList(newClient);

	Client client(newClient.fd);
	client.SetIpAddr(addrInfo);
    clients.push_back(client);
	delete addrInfo;
		// for (size_t i = 0; i < clients.size(); i++)
		// {
		// 	std::cout << "-----------------------------------------------------------" << std::endl;
		// 	std::cout << "client still in deque >" << clients[i].getNickName() << "<" << std::endl;
		// 	std::cout << "-----------------------------------------------------------" << std::endl;
		// }
    return 0;
}


void	RemoveClientFromChannel(Client &client, std::string channelName, std::vector<Channel> &channels)
{
	size_t clientIndex = 0;

	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channels[i].GetChannelName() == channelName)
		{
			if (SearchForClient(channels[i], client.getNickName(), clientIndex, MEMBER) == TRUE)
			{
				channels[i].GetChannelMembers()[clientIndex]->eraseChannelInvitedTo(channelName);
				channels[i].UnsetChannelMember(clientIndex);
			}
			else if (SearchForClient(channels[i], client.getNickName(), clientIndex, MOD) == TRUE)
			{
				channels[i].GetChannelModerators()[clientIndex]->eraseChannelInvitedTo(channelName);
				channels[i].UnsetChannelModerator(clientIndex);
			}
			BroadcastReply(channels[i], client, RPL_QUIT(client.getNickName(), client.getUserName(), client.GetIpAddr()));
			break;
		}
	}
}

int RemoveClient(Server &server, std::deque<Client> &client, std::vector<Channel> &channels, int index)
{    
    std::deque<Client>::iterator iter;

    iter = client.begin() + index;
	for (size_t i = 0; i < iter->GetChannelsJoined().size();i++)
		RemoveClientFromChannel(*iter, iter->GetChannelsJoined()[i], channels);	
	close(client[index].getFd());
    client.erase(iter);
    server.removeFd(index);
    return 0;
}

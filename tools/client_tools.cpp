
#include "../irc.hpp"

// bascially creating a new client
int AddClient(Server &server, std::deque<Client> &clients)
{
    struct pollfd newClient;
    struct sockaddr_in *addr_info;
    socklen_t addr_size = sizeof addr_info;
    newClient.fd = accept(server.getListenSocket(), (struct sockaddr *)&addr_info, &addr_size);
    newClient.events = POLLIN;
    server.setFdList(newClient);
	Client client(newClient.fd);
    clients.push_back(client);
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
			BroadcastReply(channels[i], RPL_QUIT(client.GetHostname(), client.getNickName()));
			break;
		}
	}
}

int RemoveClient(Server &server, std::deque<Client> &client, std::vector<Channel> &channels, int index)
{
    
    std::deque<Client>::iterator iter;

   
    iter = client.begin() + index;
	for (size_t i = 0; i < iter->GetChannelsJoined().size();i++)
	{
		RemoveClientFromChannel(*iter, iter->GetChannelsJoined()[i], channels);	
	}
    client.erase(iter);
    server.removeFd(index);
    return 0;
}

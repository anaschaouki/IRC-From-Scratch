
#include "../irc.hpp"

// bascially creating a new client
int AddClient(Server &server, std::deque<Client*> &clients)
{
    struct pollfd newClientPollfd;
    struct sockaddr_in *addrInfo = new sockaddr_in;
    socklen_t addrSize = sizeof addrInfo;
    newClientPollfd.fd = accept(server.getListenSocket(), (struct sockaddr *)addrInfo, &addrSize);
    newClientPollfd.events = POLLIN;
    server.setFdList(newClientPollfd);

	Client *client = new Client(newClientPollfd.fd);
	client->SetIpAddr(addrInfo);
    clients.push_back(client);
	delete addrInfo;
    return 0;
}

int RemoveClient(Server &server, std::deque<Client*> &clients, std::deque<Channel> &channels, int index)
{
	// std::cout << "should be removed = " << clients[index].getNickName() << std::endl;
	std::deque<std::string> channelsJoined = clients[index]->GetChannelsJoined();
	size_t	clientIndex = 0;
	
	for (size_t i = 0; i < channelsJoined.size();i++)
	{
		for (size_t d = 0; d < channels.size(); d++)
		{
			if (channels[d].GetChannelName() == channelsJoined[i])
			{
				BroadcastReply(channels[i], clients[index], RPL_QUIT(clients[index]->getNickName(), clients[index]->getUserName(), clients[index]->GetIpAddr()));
					std::cout << std::endl; 
					std::cout << "----------------------------------------------"<< std::endl;
					std::cout << clients[index]->getNickName() << std::endl;
				if (SearchForClient(channels[d], clients[index]->getNickName(), clientIndex, MEMBER) == TRUE)
				{
					std::cout << clients[index] << "< | >" <<  channels[d].GetChannelMembers()[clientIndex] <<std::endl;
					std::cout << "in mem" << std::endl;
					channels[d].UnsetChannelMember(clientIndex);
				}
				else if (SearchForClient(channels[d], clients[index]->getNickName(), clientIndex, MOD) == TRUE)
				{
					std::cout << clients[index] << "< | >" <<  channels[d].GetChannelModerators()[clientIndex] <<std::endl;
					std::cout << "in mod" << std::endl;
					channels[d].UnsetChannelModerator(clientIndex);
				}
				else
				{
					std::cout << "||||||||||||||||" << channels[0].GetChannelMembers().size() << "|||||||||||||" << std::endl;
					for (size_t d = 0; d < channels[0].GetChannelMembers().size();d++)
					{
						std::cout << channels[0].GetChannelMembers()[d] << " | " << channels[0].GetChannelMembers()[d]->getFd() << " | "<< channels[0].GetChannelMembers()[d]->getNickName()<< std::endl;
					}
					std::cout << "||||||||||||||||" << channels[0].GetChannelModerators().size() << "|||||||||||||" << std::endl;
					for (size_t d = 0; d < channels[0].GetChannelModerators().size();d++)
					{
						std::cout << channels[0].GetChannelModerators()[d] << " | " << channels[0].GetChannelModerators()[d]->getFd() << " | "<< channels[0].GetChannelModerators()[d]->getNickName() << std::endl;
					}
				}
					std::cout << std::endl;
					std::cout << "----------------------------------------------"<< std::endl;
				break;
			}
		}
	}
	// RemoveClientFromChannels(client, channels, index);	
	// if (!channels.empty())
	// {
	// 	std::cout << "-----------------------after client is gone----------------------------" << std::endl;
	// 	std::cout << "-----------------------" << channels[0].GetChannelMembers().size() << "---------------------------" << std::endl;
		
	// 	for (size_t d = 0; d < channels[0].GetChannelMembers().size();d++)
	// 	{
	// 		std::cout << channels[0].GetChannelMembers()[d] << " | " << channels[0].GetChannelMembers()[d]->getFd() << std::endl;
	// 	}
	// 	std::cout << "-----------------------" << channels[0].GetChannelModerators().size() << "---------------------------" << std::endl;
	// 	for (size_t d = 0; d < channels[0].GetChannelModerators().size();d++)
	// 	{
	// 		std::cout << channels[0].GetChannelModerators()[d] << " | " << channels[0].GetChannelModerators()[d]->getFd() << std::endl;
	// 	}
	// 	std::cout << "-------------------------end--------------------------" << std::endl;
	// }
	close(clients[index]->getFd());
	delete clients[index];
    clients.erase(clients.begin() + index);
    server.removeFd(index);
		std::cout << std::endl;
		std::cout << "---------------------clients---left-------------------------"<< std::endl;
		std::cout << "--------------index-------" << index << "-------------------------"<< std::endl;
	for (size_t i = 0; i< clients.size(); i++)
	{
		std::cout << clients[i] << "|" << clients[i]->getFd() << std::endl;
	}
		std::cout << "------------------------end----------------------"<< std::endl;
		std::cout << std::endl;
    return 0;
}

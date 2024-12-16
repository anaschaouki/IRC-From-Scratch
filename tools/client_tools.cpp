
#include "../irc.hpp"

// bascially creating a new client
int AddClient(Server &server, std::deque<Client*> &clients)
{
    struct pollfd newClientPollfd;
    struct sockaddr_in *addrInfo = new sockaddr_in;
    socklen_t addrSize = sizeof(struct sockaddr_in);
	std::cout << "addr size " << addrSize << std::endl;
    newClientPollfd.fd = accept(server.GetListenSocket(), (struct sockaddr *)addrInfo, &addrSize);
	if (fcntl(newClientPollfd.fd, O_NONBLOCK, F_SETFL) != 0)
		perror("fcntl");
    newClientPollfd.events = POLLIN;
    server.SetFdList(newClientPollfd);

	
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
	
	std::cout << "size << " << channelsJoined.size() << std::endl;
	for (size_t i = 0; i < channelsJoined.size();i++)
	{
		std::cout << "loop " << channelsJoined[i] << std::endl;
		for (size_t d = 0; d < channels.size(); d++)
		{
			std::cout << "loop " << channelsJoined[i] << " == " << channels[d].GetChannelName() << std::endl;
			if (channels[d].GetChannelName() == channelsJoined[i])
			{
				BroadcastReply(channels[i], clients[index], RPL_QUIT(clients[index]->getNickName(), clients[index]->getUserName(), clients[index]->GetIpAddr()));
				// 	std::cout << std::endl; 
				// 	std::cout << "----------------------------------------------"<< std::endl;
				// 	std::cout << clients[index]->getNickName() << std::endl;
				// if (SearchForClient(channels[d], clients[index]->getNickName(), clientIndex, MEMBER) == TRUE)
				// {
				// 	std::cout << clients[index] << "< | >" <<  channels[d].GetChannelMembers()[clientIndex] <<std::endl;
				// 	std::cout << "in mem" << std::endl;
				// 	channels[d].UnsetChannelMember(clientIndex);
				// }
				// if (SearchForClient(channels[d], clients[index]->getNickName(), clientIndex, MOD) == TRUE)
				// {
				// 	std::cout << clients[index] << "< | >" <<  channels[d].GetChannelModerators()[clientIndex] <<std::endl;
				// 	std::cout << "in mod" << std::endl;
				// 	channels[d].UnsetChannelModerator(clientIndex);
				// }
				// else
					std::cout << "||||||||||||||||" << channels[0].GetChannelModerators().size() << "||||||9abl|||||||" << std::endl;
					for (size_t d = 0; d < channels[0].GetChannelModerators().size();d++)
					{
						std::cout << channels[0].GetChannelModerators()[d] << " | " << channels[0].GetChannelModerators()[d]->getFd() << " | "<< channels[0].GetChannelModerators()[d]->getNickName() << std::endl;
					}
					std::cout << std::endl;
					std::cout << "---------------------------------------------------------------------" << std::endl;
				if (SearchForClient(channels[d], clients[index]->getNickName(), clientIndex, MEMBER) == TRUE)
					channels[d].UnsetChannelMember(clientIndex, false);
				else if (SearchForClient(channels[d], clients[index]->getNickName(), clientIndex, MOD) == TRUE)
					channels[d].UnsetChannelModerator(clientIndex, false);
					std::cout << "||||||||||||||||" << channels[0].GetChannelModerators().size() << "||||||ba3d|||||||" << std::endl;
					for (size_t d = 0; d < channels[0].GetChannelModerators().size();d++)
					{
						std::cout << channels[0].GetChannelModerators()[d] << " | " << channels[0].GetChannelModerators()[d]->getFd() << " | "<< channels[0].GetChannelModerators()[d]->getNickName() << std::endl;
					}
					std::cout << std::endl;
					std::cout << "---------------------------------------------------------------------" << std::endl;
				break;
			}
		}
	}
	close(clients[index]->getFd());
	delete clients[index];
    clients.erase(clients.begin() + index);
    server.RemoveFd(index);
    return 0;
}

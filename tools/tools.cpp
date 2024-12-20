/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hlaadiou <hlaadiou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 18:20:44 by anchaouk          #+#    #+#             */
/*   Updated: 2024/12/19 11:07:36 by hlaadiou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int CreateTcpSocket()
{
	int socketFd;
	socketFd = socket(AF_INET, SOCK_STREAM, 0);
	if (socketFd == -1)
	{
		perror("Listen Socket");
		exit(1);
	}
	
	return socketFd;
}

sockaddr_in *CreateServerAddress(int port)
{
	struct sockaddr_in *serverAddr = NULL;
	try
	{
		serverAddr = new sockaddr_in;
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
		exit(2);
	}
	memset(serverAddr, 0, sizeof(sockaddr_in));
	serverAddr->sin_family = AF_INET;
	serverAddr->sin_port = htons(port);
	serverAddr->sin_addr.s_addr = INADDR_ANY;
	return serverAddr;
}

int SendError(Client *client, std::string errorMessage)
{
	ssize_t buffLen;
	int returnStatus;

	buffLen = errorMessage.size();
	returnStatus = send(client->getFd(), errorMessage.c_str(), buffLen, SO_NOSIGPIPE);
	if (returnStatus != buffLen)
		perror("send in SendError");
	return -1;
}

int SendReply(Client *client, std::string errorMessage)
{
	ssize_t buffLen;

	buffLen = errorMessage.size();
	if (send(client->getFd(), errorMessage.c_str(), buffLen, SO_NOSIGPIPE) != buffLen)
		perror("send in SendReply");
	return -1;
}

int	BroadcastReply(Channel &channel, Client *client, std::string reply)
{
	ssize_t			replySize;

	replySize = reply.size();
	for (size_t d = 0; d < channel.GetChannelMembers().size(); d++)
	{
		if (channel.GetChannelMembers()[d] == client)
			continue;
		if (send(channel.GetChannelMembers()[d]->getFd(), reply.c_str(), replySize, SO_NOSIGPIPE) != replySize)
			perror("send in BroadcastReply");
	}
	for (size_t d = 0; d < channel.GetChannelModerators().size(); d++)
	{
		if (channel.GetChannelModerators()[d] == client)
			continue;
		if (send(channel.GetChannelModerators()[d]->getFd(), reply.c_str(), replySize, SO_NOSIGPIPE) != replySize)
			perror("send in BroadcastReply");
	}
	return 0;
}

int	BroadcastReplyMembers(Channel &channel, std::string reply)
{
	ssize_t			replySize;

	replySize = reply.size();
	for (size_t d = 0; d < channel.GetChannelMembers().size(); d++)
	{
		if (send(channel.GetChannelMembers()[d]->getFd(), reply.c_str(), replySize, SO_NOSIGPIPE) != replySize)
			perror("send in BroadcastReplyMembers");
	}
	for (size_t d = 0; d < channel.GetChannelModerators().size(); d++)
	{
		if (send(channel.GetChannelModerators()[d]->getFd(), reply.c_str(), replySize, SO_NOSIGPIPE) != replySize)
			perror("send in BroadcastReplyMembers");
	}
	return 0;
}

int	CheckIfReplySent(std::vector<std::string> &nickNames, std::string const &nickName)
{
	for (size_t i = 0; i < nickNames.size(); i++)
	{
		if (nickNames[i] == nickName)
			return TRUE;
	}
	return FALSE;
}

int	BroadcastReplyForAll(Client *client, std::deque<Channel> &channels, std::string reply)
{
	ssize_t						replySize;
	std::vector<std::string>	nickNames;

	replySize = reply.size();
	nickNames.push_back(client->getNickName());
	for (size_t i = 0; i < client->GetChannelsJoined().size();i++)
	{
		for (size_t j = 0; j < channels.size(); j++)
		{
			if (client->GetChannelsJoined()[i] == channels[j].GetChannelName())
			{
				for (size_t d = 0; d < channels[j].GetChannelMembers().size(); d++)
				{
					if (CheckIfReplySent(nickNames, channels[j].GetChannelMembers()[d]->getNickName()) == TRUE)
						continue;
					else
						nickNames.push_back(channels[j].GetChannelMembers()[d]->getNickName());
					if (send(channels[j].GetChannelMembers()[d]->getFd(), reply.c_str(), replySize, SO_NOSIGPIPE) != replySize)
						perror("send in BroadcastReplyForAll");
				}

				for (size_t d = 0; d < channels[j].GetChannelModerators().size(); d++)
				{
					if (CheckIfReplySent(nickNames, channels[j].GetChannelModerators()[d]->getNickName()) == TRUE)
						continue;
					else
						nickNames.push_back(channels[j].GetChannelModerators()[d]->getNickName());
					if (send(channels[j].GetChannelModerators()[d]->getFd(), reply.c_str(), replySize, SO_NOSIGPIPE) != replySize)
						perror("send in BroadcastReplyForAll");
				}
			}
		}
	}	
	return 0;
}

int	SearchForClient(Channel &channel, std::string  target, size_t &index, int flag)
{
	if (flag == MEMBER)
	{
		for (size_t i = 0; i < channel.GetChannelMembers().size();i++)
		{
			if (CapitalizeString(channel.GetChannelMembers()[i]->getNickName()) == CapitalizeString(target))
			{
				index = i;
	   			return TRUE;
			}		
		}
	}
	else if (flag == MOD)
	{
		for (size_t i = 0; i < channel.GetChannelModerators().size();i++)
		{
			if (CapitalizeString(channel.GetChannelModerators()[i]->getNickName()) == CapitalizeString(target))
			{
				index = i;
		   		return TRUE;
			}		
		}
	}
	return FALSE;
}

int GetInputAfterColon(std::stringstream &buffer, std::string &result)
{
	std::string placeholder;
	if (!result.empty() && result[0] == ':')
	{
		result.erase(0, 1);
		while (getline(buffer, placeholder, ' '))
		{
			result += " " + placeholder;
			placeholder.clear();
		}
	}
	return 0;
}

int	CheckIfClientExist(std::deque<Client*> &clients, std::string nickName)
{
	for (size_t i = 0; i < clients.size();i++)
	{
		if (clients[i]->getUserAuth() == 1 && CapitalizeString(clients[i]->getNickName()) == CapitalizeString(nickName))
			return TRUE;
	}
	return FALSE;
}	

int	ReturnClientIndex(std::deque<Client*> &clients, std::string nickName)
{
	for (size_t i = 0; i < clients.size(); i++)
	{
		if (CapitalizeString(clients[i]->getNickName()) == CapitalizeString(nickName))
			return i;
	}
	return -1;
}
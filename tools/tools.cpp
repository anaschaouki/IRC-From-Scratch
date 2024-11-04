/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hlaadiou <hlaadiou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 18:20:44 by anchaouk          #+#    #+#             */
/*   Updated: 2024/11/04 13:35:41 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

// this function creates a socket which is much like a pipe gha other end dyalo
// katkon another socket chabaka 3ankabotia
int CreateTcpSocket()
{
	int socketfd;

	socketfd = socket(AF_INET, SOCK_STREAM, 0);
	if (socketfd == -1)
	{
		std::cerr << "TCP SOCKET CREATION FAILED !" << std::endl;
		exit(-1);
	}
	return socketfd;
}

sockaddr_in *CreateServerAddress(int port)
{
	struct sockaddr_in *res = new sockaddr_in;
	res->sin_family = AF_INET;
	res->sin_port = htons(port);
	res->sin_addr.s_addr = INADDR_ANY;
	return res;
}

int SendError(Client &client, std::string errorMessage)
{
	ssize_t buffLen;

	buffLen = errorMessage.size();
	if (send(client.getFd(), errorMessage.c_str(), buffLen, 0) != buffLen)
		std::cerr << "Error: failed to send error to client" << std::endl;
	return -1;
}

int SendReply(Client &client, std::string errorMessage)
{
	ssize_t buffLen;

	buffLen = errorMessage.size();
	if (send(client.getFd(), errorMessage.c_str(), buffLen, 0) != buffLen)
		std::cerr << "Error: failed to send error to clien" << std::endl;
	return -1;
}

int	BroadcastReply(Channel &channel, std::string reply)
{
	ssize_t			replyLen;
	int				fd;

	replyLen = strlen(reply.c_str());
	fd = 0;
	for (size_t d = 0; d < channel.GetChannelModerators().size(); d++)
	{
		std::cout << "------------messageBroadcastedToMods-------------------" << std::endl;
		std::cout << channel.GetChannelModerators()[d]->getNickName() << std::endl;
		std::cout << "-------------------------------" << std::endl;
		fd = channel.GetChannelModerators()[d]->getFd();
		if (send(fd, reply.c_str(), replyLen, 0) != replyLen)
			std::cerr << "Error: cannot broadcast message !" << std::endl;
	}
	for (size_t i = 0; i < channel.GetChannelMembers().size(); i++)
	{
		std::cout << "------------messageBroadcastedToUsers-------------------" << std::endl;
		std::cout << channel.GetChannelMembers()[i]->getNickName() << std::endl;
		std::cout << "-------------------------------" << std::endl;
		fd = channel.GetChannelMembers()[i]->getFd();
		if (send(fd, reply.c_str(), replyLen, 0) != replyLen)
			std::cerr << "Error: cannot broadcast message !" << std::endl;
	}
	return 0;
}

int	SearchForClient(Channel &channel, std::string  target, size_t &index)
{
	for (size_t i = 0; i < channel.GetChannelMembers().size();i++)
	{
		if (channel.GetChannelMembers()[i]->getNickName() == target)
		{
			index = i;
	   		return TRUE;
		}		
	}
	return FALSE;
}

int	SearchForMod(Channel &channel, std::string target, size_t &index)
{
	for (size_t i = 0; i < channel.GetChannelModerators().size();i++)
	{
		if (channel.GetChannelModerators()[i]->getNickName() == target)
		{
			index = i;
	   		return TRUE;
		}		
	}
	return FALSE;
}

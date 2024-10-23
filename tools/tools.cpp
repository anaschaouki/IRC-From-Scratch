/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 18:20:44 by anchaouk          #+#    #+#             */
/*   Updated: 2024/06/15 01:02:17 by anchaouk         ###   ########.fr       */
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

int SendError(client_credentials &client, std::string errorMessage)
{
	ssize_t buffLen;

	buffLen = errorMessage.size();
	if (send(client.getFd(), errorMessage.c_str(), buffLen, 0) != buffLen)
		std::cerr << "Error: failed to send error to client" << std::endl;
	return -1;
}

int SendReply(client_credentials &client, std::string errorMessage)
{
	ssize_t buffLen;

	buffLen = errorMessage.size();
	if (send(client.getFd(), errorMessage.c_str(), buffLen, 0) != buffLen)
		std::cerr << "Error: failed to send error to clien" << std::endl;
	return -1;
}

int	BroadcastReply(client_credentials &client, Channel &channel, std::string errorMessage)
{
	std::string 	reply;
	ssize_t			replyLen;

	reply = RPL_SENDMSG(client.GetHostname(), client.getNickName(), channel.getChannelName(), errorMessage);
	replyLen = strlen(reply.c_str());
	for (size_t i = 0; i < channel.getChannelMembers().size(); i++)
	{
		if (send(channel.getChannelMembers()[i]->getFd(), reply.c_str(), replyLen, 0) != replyLen)
			std::cerr << "Error: cannot broadcast message !" << std::endl;
	}
	for (size_t i = 0; i < channel.getChannelModerators().size(); i++)
	{
		if (send(channel.getChannelModerators()[i]->getFd(), reply.c_str(), replyLen, 0) != replyLen)
			std::cerr << "Error: cannot broadcast message !" << std::endl;
	}
	return 0;
}

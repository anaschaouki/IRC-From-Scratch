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
		std::cerr << "Error: failed to send error to clien" << std::endl;
	return -1;
}

// int	BroadcastError(client_credentials &client, Channel &channel, std::string errorMessage)
// {
// 	// under construction...
// }

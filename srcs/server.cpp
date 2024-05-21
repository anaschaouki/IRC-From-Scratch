/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 14:31:28 by anchaouk          #+#    #+#             */
/*   Updated: 2024/05/21 23:09:34 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"
#include <sys/socket.h>
/*
 * Create a fd_set variable which will monitor all other active fds of the clients and that of the listering socket
 * when a new client connects the listening socket will be awakened and a new fd will open for that client
 */

/*
 * int new_client when a new client joins
 * int clientsocket[50] holds the fds of all the clients added
 * int activity check the value returned by select
 * int max_fd + 1 for select argument
 */
int main()
{
	ServerInfo serveraddr;
	int status = bind(serveraddr.ListenSocket, (sockaddr*)serveraddr.ServerIp, sizeof(*serveraddr.ServerIp));
	if (status != 0)
	{
		std::cout << "Socket Binding Failed !" << std::endl;
		exit(-1);
	}
	status = listen(serveraddr.ListenSocket, 2);
	if (status != 0)
	{
		std::cout << "listen Failed !" << std::endl;
		exit(-1);
	}
	ClientInfo clientaddr(serveraddr.ListenSocket);
	while (true)
	{
		serveraddr.sizerecieved = recv(clientaddr.ClientSocket, serveraddr.Buffer, 1024, 0);
		if (serveraddr.sizerecieved > 0)
		{
			serveraddr.Buffer[serveraddr.sizerecieved] = 0;
			std::cout << "recieved = " << serveraddr.Buffer << std::endl;
		}
		else
			break;
	}
}

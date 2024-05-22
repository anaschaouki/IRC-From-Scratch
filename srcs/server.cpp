/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 14:31:28 by anchaouk          #+#    #+#             */
/*   Updated: 2024/05/23 00:22:56 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"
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
	ServerInfo server_info;
	ClientInfo new_client;
	int status = bind(server_info.ListenSocket, (sockaddr*)server_info.ServerIp, sizeof(*server_info.ServerIp));
	if (status != 0)
	{
		std::cout << "Socket Binding Failed !" << std::endl;
		exit(-1);
	}
	status = listen(server_info.ListenSocket, 5);
	if (status != 0)
	{
		std::cout << "listen Failed !" << std::endl;
		exit(-1);
	}
	while (true)
	{
		FD_ZERO(&server_info.fd_list);
		FD_SET(server_info.ListenSocket, &server_info.fd_list);
		server_info.max_fd = server_info.ListenSocket;
		for (int i = 0; i < server_info.max_clients; i++)
		{
			server_info.fd = server_info.client_sockets[i];
			if (server_info.fd > 0)
				FD_SET(server_info.fd, &server_info.fd_list);
			if (server_info.fd > server_info.max_fd)
				server_info.max_fd = server_info.fd;
		}
		std::cout << "max fd = " << server_info.max_fd << std::endl;
		status = select(server_info.max_fd + 1, &server_info.fd_list, NULL, NULL, NULL);
		if (status == -1 && errno != EINTR)
		{
			perror("select");
			std::cerr << "Select Failed !" << std::endl;
		}
		puts("past select");
		if (FD_ISSET(server_info.ListenSocket, &server_info.fd_list))
		{
			std::cout << "inside add client" << std::endl;
			// create socket for new client
			new_client.Fill(server_info.ListenSocket);
			std::cout << "inside add client 2" << std::endl;
			const char *greetings = "Welcome to our Only Fans Server !\n";
			ssize_t len = strlen(greetings);
			puts("client created");
			if (send(new_client.ClientSocket, greetings, len, 0) != len)
			{
				std::cerr << "Greeting Message Failed To Send !" << std::endl;
				exit(-1);
			}
			std::cout << "Greeting Message sent !" << std::endl;
			// add new client to the list
			for (int i = 0; i < server_info.max_clients; i++)
			{
				if (server_info.client_sockets[i] == 0)
				{
					server_info.client_sockets[i] = new_client.ClientSocket;
					std::cout << "added new client number " << new_client.ClientSocket << " to client_sockets." << std::endl;
					break;
				}
			}
		}
			// check if someone disconected or sent a message
		for (int i = 0; i < server_info.max_clients; i++)
		{
			server_info.fd = server_info.client_sockets[i];
			if (FD_ISSET(server_info.fd, &server_info.fd_list))
			{
				status = recv(server_info.fd, &server_info.Buffer, 1024, 0);
				if (status == 0)
				{
					std::cout << "Socket number " << server_info.fd << " disconnected." << std::endl;
					close(server_info.fd);
					server_info.client_sockets[i] = 0;
				}
				else
				{
					server_info.Buffer[status] = 0;
					ssize_t buflen = strlen(server_info.Buffer);
					if (send(new_client.ClientSocket, server_info.Buffer, buflen, 0) != buflen)
					{
						std::cerr << "recieved message cant be sent back !" << std::endl;
						exit(-1);
					} 
					std::cout << "recieved message sent for "<< server_info.fd << " back !" << std::endl;
				}
			}

		}
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 14:31:28 by anchaouk          #+#    #+#             */
/*   Updated: 2024/06/15 01:42:59 by anchaouk         ###   ########.fr       */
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

int	try_commands(std::vector<client_credentials> &client_cred, int index, std::string cmd, ServerInfo &server_info)
{
	char		c;
	std::string cmd_res;
	size_t			i = 0;
	while (i < cmd.size() && cmd[i] != ' ' && cmd[i] != '\n' && cmd[i] != ':')
	{
		cmd_res += cmd[i];
		i++;
	}
	i = 0;
	while (i < cmd_res.size())
	{
		c = toupper(cmd_res[i]);
		cmd_res[i] = c;
		i++;
	}
	if (cmd_res == "NICK")
		return (nick(client_cred, cmd, index));
	if (cmd_res == "USER")
		return (user(client_cred, cmd, index));
	if (cmd_res == "PASS")
		return (pass(client_cred, cmd, index, server_info));
	return -1;
}

int	add_client(std::vector<struct pollfd> &fd_list, std::vector<client_credentials> &client_cred, int listen_socket)
{
	struct pollfd new_client;
	struct sockaddr_in *addr_info;
	socklen_t addr_size = sizeof addr_info;

	new_client.fd = accept(listen_socket, (struct sockaddr*)&addr_info, &addr_size); 
	new_client.events = POLLIN;
	fd_list.push_back(new_client);
	client_cred.push_back(new_client.fd);
	return 0;
}


int	remove_client(std::vector<struct pollfd> &fd_list, std::vector<client_credentials> &client_cred, int index)
{
	std::vector<struct pollfd>::iterator iter;
	std::vector<client_credentials>::iterator iter_c;

	iter = fd_list.begin() + (index);
	iter_c = client_cred.begin() + index;
	fd_list.erase(iter);
	client_cred.erase(iter_c);
	return 0;
}

int main(int ac, char **av)
{
	if (ac != 3)
	{
		std::cerr << "usage: ./ircserv <port> <password>" << std::endl; 
		return -1;
	}
	ServerInfo server_info(av[2], av[1]);
	std::vector<client_credentials> client_cred;
	const char *greetings = "Welcome to our Only Fans Server !\nYou seem to be unauthenticated by the server !\nTo authenticate yourself you have three commands at your disposal:\n-pass: the server's password\n-nick: to set your nickname\n";
	ssize_t len = strlen(greetings);
	int status = 0;
	int recv_ret = 0;
	if (bind(server_info.ListenSocket, (sockaddr*)server_info.ServerIp, sizeof(*server_info.ServerIp)) == -1)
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
	client_cred.push_back(server_info.ListenSocket);
	while (true)
	{
		status = poll(&server_info.fd_list[0], server_info.fd_list.size(), 5000);
		if (status == -1 || status == 0)
			perror("poll");
		else if (server_info.fd_list[0].revents & POLLIN)
		{
			// create socket for new client
			add_client(server_info.fd_list, client_cred,  server_info.ListenSocket);
			puts("client created");
			if (send((server_info.fd_list.end() - 1)->fd, greetings, len, 0) != len)
			{
				std::cerr << "Greeting Message Failed To Send For " << (server_info.fd_list.end() -2)->fd << " !"<< std::endl;
				exit(-1);
			}
			//recv_ret = recv(server_info.fd_list[i].fd, &server_info.Buffer, 1024, 0);
			std::cout << "Greeting Message sent !" << std::endl;
			// add new client to the list
		}
		// check if someone disconected or sent a message
		for (size_t i = 1; i < server_info.fd_list.size(); i++)
		{
			if (server_info.fd_list[i].revents & POLLIN)
			{
				recv_ret = recv(server_info.fd_list[i].fd, &server_info.Buffer, 1024, 0);
				if (recv_ret == 0)
				{
					std::cout << "Socket number " << server_info.fd_list[i].fd << " disconnected." << std::endl;
					close(server_info.fd_list[i].fd);
					remove_client(server_info.fd_list, client_cred, i);
				}
				else
				{
					server_info.Buffer[recv_ret] = 0;
					ssize_t buflen = strlen(server_info.Buffer);
					if (try_commands(client_cred, i, server_info.Buffer, server_info) == 0)
						continue;
					if (send(server_info.fd_list[i].fd, server_info.Buffer, buflen, 0) != buflen)
					{
						std::cerr << "recieved message cant be sent back !" << std::endl;
						exit(-1);
					} 
					std::cout << "recieved message sent for "<< server_info.fd_list[i].fd << " back !" << std::endl;
					std::cout << "recieved message sent for "<< server_info.Buffer << std::endl;
				}
			}

		}
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerInfo.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/21 22:15:44 by anchaouk          #+#    #+#             */
/*   Updated: 2024/06/15 01:38:45 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

ServerInfo::ServerInfo(std::string password, char *port)
{
	int	true_val = 1;
	ListenSocket = CreateTcpSocket();
	setsockopt(ListenSocket, SOL_SOCKET, SO_REUSEADDR, &true_val, sizeof(true_val));	
	ServerIp = CreateServerAddress(atoi(port));
	struct pollfd listen_fd;
	listen_fd.fd = ListenSocket;
	listen_fd.events = POLLIN;
	server_pass = password;
	fd_list.push_back(listen_fd);
}

ServerInfo::~ServerInfo()
{
	close(ListenSocket);
}


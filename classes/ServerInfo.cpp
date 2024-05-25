/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerInfo.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/21 22:15:44 by anchaouk          #+#    #+#             */
/*   Updated: 2024/05/25 00:39:50 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

ServerInfo::ServerInfo()
{
	int	true_val = 1;
	max_clients = 50;
	max_fd = 0;
	ListenSocket = CreateTcpSocket();
	setsockopt(ListenSocket, SOL_SOCKET, SO_REUSEADDR, &true_val, sizeof(true_val));	
	ServerIp = CreateServerAddress(6969);
	struct pollfd listen_fd;
	listen_fd.fd = ListenSocket;
	listen_fd.events = POLLIN;
	fd_list.push_back(listen_fd);
}

ServerInfo::~ServerInfo()
{
	close(ListenSocket);
}


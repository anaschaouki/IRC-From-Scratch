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

int error_handler(client_credentials &client_cred, size_t num)
{
	ssize_t buff_len;
	std::string no431;
	std::string no432;
	std::string no433;
	std::string no461;
	std::string no462;

	buff_len = 0;
	no461 = "Error(461): Not enough parameters\n";
	no462 = "Error(462): You may not register\n";
	no431 = "Error(431): No nickname given\n";
	no432 = "Error(432): invalid nickname only numbers and characters are available !\n";
	no433 = "Error(433): This nickname is already in use. Please choose a different nickname.\n";
	if (num == 461)
	{
		buff_len = no461.size();
		if (send(client_cred.fd, no461.c_str(), buff_len, 0) != buff_len)
			std::cerr << "Error: failed to send error 461 !" << std::endl;
	}
	else if (num == 462)
	{
		buff_len = no462.size();
		if (send(client_cred.fd, no462.c_str(), buff_len, 0) != buff_len)
			std::cerr << "Error: failed to send error 462 !" << std::endl;
	}
	return 0;
}
/*
addrinfo *CreateIpStruct(const char *ip, const char *port)
{
	struct addrinfo *res;
	struct addrinfo hints;
	res = NULL;
	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	if (getaddrinfo(ip, port, &hints, &res) != 0)
	{
		std::cout << "IP STRUCT CREATING FAILED !" << std::endl;
		exit (-1);
	}
	return res;
}
*/

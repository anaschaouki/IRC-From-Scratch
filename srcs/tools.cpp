/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 18:20:44 by anchaouk          #+#    #+#             */
/*   Updated: 2024/05/18 18:03:05 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int	check_credentials(char **av)
{

	std::cout << av[1] << std::endl;
	std::cout << av[2] << std::endl;
	return 0;
}

int	CreateTcpSocket()
{
	int socketfd;

	socketfd = socket(AF_INET, SOCK_STREAM, 0);
	if (socketfd == -1)
	{
		std::cerr << "TCP SOCKET CREATION FAILED !" << std::endl;
		exit (-1);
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

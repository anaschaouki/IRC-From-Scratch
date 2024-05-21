/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/22 17:17:10 by anchaouk          #+#    #+#             */
/*   Updated: 2024/05/17 20:59:41 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp" 
#include <libc.h>
int main(int ac, char **av)
{
	if (ac == 3)
	{
		(void)av;
		struct addrinfo *itr;
		struct addrinfo *res = CreateIpStruct("142.251.32.46", "80");
		int status = 0;
		int socketfd = CreateTcpSocket();
		const char *request = "GET \\ HTTP/1.1\r\nHost:google.com\r\n\r\n";
		char buffer[1024];
		if (status == 0)
		{
			itr = res;
			while (itr != NULL)
			{
				socketfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
				status = connect(socketfd, itr->ai_addr, itr->ai_addrlen);
				if (status == 0)
					std::cerr << "success !" << std::endl;
				else
					std::cerr << "cant connect !" << std::endl;
				itr = itr->ai_next;
			}
			if (status == 0)
			{
				std::cout << "connection succesful !" << std::endl;
				std::cout << "sending request ...." << std::endl;
				send(socketfd, request, strlen(request), 0);
					std::cout << "request sent succesfully" << std::endl;
				recv(socketfd, buffer, 1024, 0);
					std::cout << "response : " << buffer << std::endl;

			}
			std::cout << "status = " << status << std::endl;
		}
		close(socketfd);
		delete res;
	}
	else
		std::cout << "usage: ./ircserv [Portnumber] [Password]" << std::endl;
}

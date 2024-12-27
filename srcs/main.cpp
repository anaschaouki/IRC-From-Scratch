/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/18 14:31:28 by anchaouk          #+#    #+#             */
/*   Updated: 2024/06/15 06:26:40 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int	CheckRange(std::string port)
{
	const char		*str = port.c_str();
	char			*end = NULL;
	errno = 0;
	unsigned long	i;
	i = strtoul(str, &end, 10);
	if (errno == ERANGE || i > 65535 || i == 0)
	{
		std::cerr << "Error: invalid port number !" << std::endl;
		return FALSE;
	}
	return TRUE;
}

int	ParseInput(std::string port, std::string password)
{
	if (port.empty() || password.empty())
		return FALSE;
	for (size_t i = 0; i < port.size(); i++)
	{
		if (!isdigit(port[i]))
			return FALSE;
	}
	if (CheckRange(port) != TRUE)
		return FALSE;
	if (password.find(' ') != std::string::npos)
		return FALSE;
	return TRUE;
}

int main(int ac, char **av)
{
	signal(SIGPIPE, SIG_IGN);
	if (ac != 3 || ParseInput(av[1], av[2]) == FALSE)
	{
		std::cerr << "usage: ./ircserv <port> <password>" << std::endl;
		return -1;
	}
	else
		launch_server(av);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hlaadiou <hlaadiou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/14 21:57:49 by anchaouk          #+#    #+#             */
/*   Updated: 2024/12/10 18:33:51 by hlaadiou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int Pass(std::deque<Client*> &clients, std::string cmd, size_t index, Server &server_info)
{
	std::string password;
	std::string command;
	std::stringstream buffer(cmd);

	while (getline(buffer, command, ' ') && command.empty()){}
	while (getline(buffer, password, ' '))
	{
		if (!password.empty())
		{
			if (password[0] == ':')
				GetInputAfterColon(buffer, password);
			break;
		}
	}
	if (clients[index]->getUserAuth() == 1)
		return (SendError(clients[index], ERR_ALREADYREGISTERED(clients[index]->getNickName(), clients[index]->GetHostname())));
	else if (password.empty())
		return (SendError(clients[index], ERR_NEEDMOREPARAMS(clients[index]->getNickName(), clients[index]->GetHostname(), "PASS")));
	else if (password == server_info.GetServerPass())
		clients[index]->setPassValid(1);
	else if (password != server_info.GetServerPass())
	{
		clients[index]->setPassValid(0);
		clients[index]->setUserAuth(0);
		return (SendError(clients[index], ERR_PASSWDMISMATCH(clients[index]->getNickName(), clients[index]->GetHostname())));
	}
	return 0;
}

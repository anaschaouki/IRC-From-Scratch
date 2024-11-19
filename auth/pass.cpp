/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hlaadiou <hlaadiou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/14 21:57:49 by anchaouk          #+#    #+#             */
/*   Updated: 2024/11/07 19:44:21 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

// tanrja3 nt2akad but so far so good
// take the last param or the first must ask ex: pass gg hh
// password change if pass command is done again (fixed)
// >pass<  w
// >pass        < w
// >     pass<  w
//ila sift pong walo
int Pass(std::deque<Client> &client_cred, std::string cmd, size_t index, Server &server_info)
{
	std::string password;
	std::string command;
	std::stringstream buffer(cmd);

	while (getline(buffer, command, ' '))
	{
		if (!command.empty())
			break;
	}
	while (getline(buffer, password, ' '))
	{
		if (!password.empty())
		{
			if (password[0] == ':')
				GetInputAfterColon(buffer, password);
			break;
		}
	}
	if (client_cred[index].getUserAuth() == 1)
		return (SendError(client_cred[index], ERR_ALREADYREGISTERED(client_cred[index].getNickName(), client_cred[index].GetHostname())));
	else if (password.empty())
		return (SendError(client_cred[index], ERR_NEEDMOREPARAMS(client_cred[index].getNickName(), client_cred[index].GetHostname(), "PASS")));
	else if (password == server_info.getServerPass())
		client_cred[index].setPassValid(1);
	else if (password != server_info.getServerPass())
	{
		client_cred[index].setPassValid(0);
		client_cred[index].setUserAuth(0);
		return (SendError(client_cred[index], ERR_PASSWDMISMATCH(client_cred[index].getNickName(), client_cred[index].GetHostname())));
	}
	return 0;
}

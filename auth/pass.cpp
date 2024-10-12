/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/14 21:57:49 by anchaouk          #+#    #+#             */
/*   Updated: 2024/06/14 22:44:48 by anchaouk         ###   ########.fr       */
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
int pass(std::vector<client_credentials> &client_cred, std::string cmd, size_t index, ServerInfo &server_info)
{
	std::string password;
	std::string command;
	std::stringstream buffer(cmd);

	while (getline(buffer, command, ' '))
	{
		if (!command.empty() && (command[0] != '\0' && command[0] != ' ' && command[0] != '\n'))
			break;
	}
	while (getline(buffer, password, ' '))
	{
		if (!password.empty() && (password[0] != '\0' && password[0] != ' ' && password[0] != '\n'))
			break;
	}
	if (!password.empty() && password[password.length() - 1] == '\n')
		password.erase(password.length() - 1, password.length());
	if (!password.empty() && password[password.length() - 1] == '\r')
		password.erase(password.length() - 1, password.length());
	if (client_cred[index].getUserAuth() == 1)
		return (SendError(client_cred[index], ERR_ALREADYREGISTERED(client_cred[index].getNickName(), client_cred[index].GetHostname())));
	else if (password.empty())
		return (SendError(client_cred[index], ERR_NEEDMOREPARAMS(client_cred[index].getNickName(), client_cred[index].GetHostname())));
	else if (password == server_info.getServerPass())
		client_cred[index].setPassValid(1);
	else if (password != server_info.getServerPass())
	{
		client_cred[index].setPassValid(0);
		client_cred[index].setUserAuth(0);
		return (SendError(client_cred[index],  ERR_PASSWDMISMATCH(client_cred[index].getNickName(), client_cred[index].GetHostname())));
	}
	return 0;
}

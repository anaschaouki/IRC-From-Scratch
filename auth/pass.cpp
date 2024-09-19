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
	// pass w user
	// dunno behiavor if dkhelti password correct w during auth dkhltiha
	if (client_cred[index].user_auth == 1)
		return (error_handler(client_cred[index], 462));
	else if (password.empty())
		return (error_handler(client_cred[index], 461));
	else if (password == server_info.server_pass)
		client_cred[index].pass_valid = 1;
	else if (password != server_info.server_pass)
		return (error_handler(client_cred[index], 464));
	return 0;
}

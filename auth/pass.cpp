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

int	pass(std::vector<client_credentials> &client_cred, std::string nickname, size_t index, ServerInfo &server_info)
{
	if (client_cred[index].pass_valid == 1)
		return(error_handler(client_cred[index], 462)); 
	if (nickname == server_info.server_pass)
		client_cred[index].pass_valid = 1;

	return 0;
}


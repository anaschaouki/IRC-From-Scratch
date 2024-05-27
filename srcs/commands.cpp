/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 02:21:18 by anchaouk          #+#    #+#             */
/*   Updated: 2024/05/27 06:22:14 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int	nick(std::vector<client_credentials> &client_cred, std::string nickname, size_t index)
{
	std::stringstream 		buffer(nickname);
	std::string 			str;
	std::vector<std::string> result;
	size_t						i;

	i = 0;
	while(std::getline(buffer, str, ' '))
		result.push_back(str);
	if (result.size() == 1)
	{
		std::cerr << "Error(431): No nickname given" << std::endl;
		return 0;
	}
	else
	{
		while (i < client_cred.size())
		{
			if (client_cred[i].nick_name == result[1] && i != index)
			{
				std::cerr << "Error(443): This nickname is already in use. Please choose a different nickname." << std::endl;
			return 0;
			}
			i++;
		}
		client_cred[index].nick_name = result[1];
	}
	return 0;
}

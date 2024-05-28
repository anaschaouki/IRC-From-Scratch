/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 02:21:18 by anchaouk          #+#    #+#             */
/*   Updated: 2024/05/28 03:16:46 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

int	check_ifalphanum(char c)
{
	if (isdigit(c) || isalpha(c) || c == '\n' || c == '\r'|| c == '_')
		return 0;
	return -1;
}

int	nick(std::vector<client_credentials> &client_cred, std::string nickname, size_t index)
{
	std::stringstream 		buffer(nickname);
	std::string 			str;
	std::vector<std::string> result;
	size_t						i;

	i = 0;
	std::cout << "og =" << nickname << std::endl;
	while(std::getline(buffer, str, ' '))
	{
		if (str[0] != '\0' && str[0] != ' ' && str[0] != '\n')
			result.push_back(str);
	}
	if (result.size() == 1 || (result.size() == 2 && result[1][0] == ':'))
	{
		std::cerr << "Error(431): No nickname given" << std::endl;
		return 0;
	}
	else
	{
		while (i < result[1].size())
		{
			if (check_ifalphanum(result[1][i]) == -1)
			{
				std::cout << "invalid nick =" << result[1] << std::endl;
				std::cerr << "Error(432): invalid nickname only numbers and characters are available !" << std::endl;
				return 0;
			}
			if (result[1][i] == '\n' || result[1][i] == '\r')
				result[1][i] = 0;
			i++;
		}
	}
	while (i < client_cred.size())
	{
		if (client_cred[i].nick_name == result[1] && i != index)
		{
			std::cerr << "Error(433): This nickname is already in use. Please choose a different nickname." << std::endl;
		return 0;
		}
		i++;
	}
	client_cred[index].nick_name = result[1];
	std::cout << "Your are known now as " << result[1] << std::endl;
	return 0;
}

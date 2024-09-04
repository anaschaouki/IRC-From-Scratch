/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   user.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/03 19:06:22 by anchaouk          #+#    #+#             */
/*   Updated: 2024/06/13 22:41:50 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

// checks if the user already registered
int check_if_regist(client_credentials &client_cred)
{
	if (!client_cred.user_name.empty() || !client_cred.real_name.empty())
	{
		error_handler(client_cred, 462);
		return -1;
	}
	return 0;
}

int user(std::vector<client_credentials> &client_cred, std::string data, size_t index)
{
	std::stringstream buffer(data);
	std::string str;
	std::vector<std::string> result;
	std::string realname;

	if (check_if_regist(client_cred[index]) == -1)
		return 0;
	while (std::getline(buffer, str, ' '))
	{
		if (str[0] != '\0' && str[0] != ' ' && str[0] != '\n')
			result.push_back(str);
		std::cout << "str =" << str << "|" << std::endl;
	}
	if (result.size() < 5)
		return (error_handler(client_cred[index], 461));
	client_cred[index].user_name = result[1];
	if (result[4][0] == ':')
		result[4].erase(0, 1);
	for (size_t i = 4; i < result.size(); i++)
		client_cred[index].real_name += result[i];
	std::cout << "user = " << client_cred[index].user_name << std::endl;
	std::cout << "real= " << client_cred[index].real_name << std::endl;
	return 0;
}
// Command: USER
// Parameters: <username> <hostname> <servername> <realname>
// Example: USER guest tolmoon tolsun :Ronnie Reagan
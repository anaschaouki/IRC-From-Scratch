/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 18:20:44 by anchaouk          #+#    #+#             */
/*   Updated: 2024/06/15 01:02:17 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

// this function creates a socket which is much like a pipe gha other end dyalo
// katkon another socket chabaka 3ankabotia
int CreateTcpSocket()
{
	int socketfd;

	socketfd = socket(AF_INET, SOCK_STREAM, 0);
	if (socketfd == -1)
	{
		std::cerr << "TCP SOCKET CREATION FAILED !" << std::endl;
		exit(-1);
	}
	return socketfd;
}

sockaddr_in *CreateServerAddress(int port)
{
	struct sockaddr_in *res = new sockaddr_in;
	res->sin_family = AF_INET;
	res->sin_port = htons(port);
	res->sin_addr.s_addr = INADDR_ANY;
	return res;
}

int error_handler(client_credentials &client_cred, size_t num)
{
	ssize_t buff_len;
	std::string error;

	buff_len = 0;

	if (num == 401)
		error = (client_cred.nick_name + " " + client_cred.recent_cmd + ERR_NOSUCHNICK_401);
	else if (num == 403)
		error = (client_cred.nick_name + " " + client_cred.recent_cmd + ERR_NOSUCHCHANNEL_403);
	else if (num == 404)
		error = (client_cred.nick_name + " " + client_cred.recent_cmd + ERR_CANNOTSENDTOCHAN_404);
	else if (num == 412)
		error = (client_cred.nick_name + " " + ERR_NOTEXTTOSEND_412);
	else if (num == 421)
		error = (client_cred.nick_name + " " + client_cred.recent_cmd + ERR_UNKNOWNCOMMAND_421);
	else if (num == 442)
		error = (client_cred.nick_name + " " + client_cred.recent_cmd + ERR_NOTONCHANNEL_442);
	else if (num == 451)
		error = (client_cred.nick_name + ERR_NOTREGISTERED_451);
	else if (num == 461)
		error = (client_cred.nick_name + ERR_NEEDMOREPARAMS_461);
	else if (num == 462)
		error = (client_cred.nick_name + ERR_ALREADYREGISTERED_462);
	else if (num == 464)
		error = (client_cred.nick_name + ERR_PASSWDMISMATCH_464);
	else if (num == 431)
		error = (client_cred.nick_name + ERR_NONICKNAMEGIVEN_431);
	else if (num == 432)
		error = (client_cred.nick_name + ERR_ERRONEUSNICKNAME_432);
	else if (num == 433)
		error = (client_cred.nick_name + ERR_NICKNAMEINUSE_433);
	else if (num == 482)
		error = (client_cred.nick_name + " " + client_cred.recent_cmd + ERR_CHANOPRIVSNEEDED_482);
	buff_len = error.size();
	if (send(client_cred.fd, error.c_str(), buff_len, 0) != buff_len)
		std::cerr << "Error: failed to send error to clien" << std::endl;
	return 0;
}

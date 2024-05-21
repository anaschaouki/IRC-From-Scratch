/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ServerInfo.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/21 22:15:44 by anchaouk          #+#    #+#             */
/*   Updated: 2024/05/21 22:16:21 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

ServerInfo::ServerInfo()
{
	ListenSocket = CreateTcpSocket();
	ServerIp = CreateServerAddress(6969);
}

ServerInfo::~ServerInfo()
{
	close(ListenSocket);
}


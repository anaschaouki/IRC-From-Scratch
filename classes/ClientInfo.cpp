/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ClientInfo.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anchaouk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/21 22:14:28 by anchaouk          #+#    #+#             */
/*   Updated: 2024/05/21 22:19:07 by anchaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../irc.hpp"

ClientInfo::ClientInfo(int listensocket)
{
	ClientIp_Size = sizeof(ClientIp);
	ClientSocket = accept(listensocket, (struct sockaddr*)&ClientIp, (socklen_t *)&ClientIp_Size);
}

ClientInfo::~ClientInfo()
{
	close(ClientSocket);
}

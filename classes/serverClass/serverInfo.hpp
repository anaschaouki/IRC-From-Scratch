#pragma once

#include "../../irc.hpp"

class ServerInfo
{
public:
    int ListenSocket;                   // master socket
    std::string server_pass;            // server password
    const char *greetings_message;      // the only fans greetings message
    struct sockaddr_in *ServerIp;       // struct for server address
    char Buffer[1024];                  // buffer to store the recieved data
    std::vector<struct pollfd> fd_list; // for poll
    ServerInfo();
    ServerInfo(std::string password, char *port);
    ~ServerInfo();
};
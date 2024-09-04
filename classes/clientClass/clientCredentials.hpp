#pragma once

#include "../../irc.hpp"

class client_credentials
{
public:
    int fd;
    int user_auth;
    int pass_valid;
    std::string nick_name;
    std::string user_name;
    std::string real_name;
    client_credentials();
    client_credentials(int socket);
    ~client_credentials();
};

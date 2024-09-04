
#include "clientCredentials.hpp"

client_credentials::client_credentials()
{
    nick_name = "*";
    pass_valid = 0;
    user_auth = 0;
}

client_credentials::client_credentials(int socket)
{
    fd = socket;
    nick_name = "*";
    pass_valid = 0;
    user_auth = 0;
}

client_credentials::~client_credentials()
{
}
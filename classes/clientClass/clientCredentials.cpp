
#include "clientCredentials.hpp"

client_credentials::client_credentials()
{
    nick_name = "*";
    pass_valid = 0;
    user_auth = 0;
}

client_credentials::client_credentials(int socket)
{
    char buffer[256];
    fd = socket;
    nick_name = "*";
    pass_valid = 0;
    user_auth = 0;
    gethostname(buffer, sizeof(buffer));
    serversHostname_ = buffer;
}

client_credentials::~client_credentials()
{
}

int			client_credentials::getFd()
{
    return fd;
}
int			client_credentials::getUserAuth()
{
    return user_auth;
}
int			 client_credentials::getPassValid()
{
    return pass_valid;
}
std::string	client_credentials::getNickName()
{
    return nick_name;
}
std::string	client_credentials::getUserName()
{
    return user_name;
}
std::string	client_credentials::getRealName()
{
    return real_name;
}
std::string	client_credentials::getrecentCmd()
{
    return recent_cmd;
}

std::string client_credentials::GetHostname()
{
    return serversHostname_;
}

void        client_credentials::setFd(int fd)
{
    this->fd = fd;
}
void		client_credentials::setUserAuth(int userauth)
{
    this->user_auth = user_auth;
}
void		client_credentials::setPassValid(int passvalid)
{
    this->pass_valid = passvalid;
}
void    	client_credentials::setNickName(std::string nickname)
{
    this->nick_name = nickname;
}
void    	client_credentials::setUserName(std::string username)
{
    this->user_name = username;
}
void    	client_credentials::setRealName(std::string realname)
{
    this->real_name = realname;
}
void    	client_credentials::setrecentCmd(std::string recentcmd)
{
    this->recent_cmd = recentcmd;
}
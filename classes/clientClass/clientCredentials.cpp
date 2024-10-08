
#include "clientCredentials.hpp"

client_credentials::client_credentials()
{
    nickName_ = "*";
    passValid_ = 0;
    userAuth_ = 0;
}

client_credentials::client_credentials(int socket)
{
    char buffer[256];
    fd_ = socket;
    nickName_ = "*";
    passValid_ = 0;
    userAuth_ = 0;
    gethostname(buffer, sizeof(buffer));
    serversHostname_ = buffer;
}

client_credentials::~client_credentials()
{
}

int			client_credentials::getFd()
{
    return fd_;
}
int			client_credentials::getUserAuth()
{
    return userAuth_;
}
int			 client_credentials::getPassValid()
{
    return passValid_;
}
std::string	client_credentials::getNickName()
{
    return nickName_;
}
std::string	client_credentials::getUserName()
{
    return userName_;
}
std::string	client_credentials::getRealName()
{
    return realName_;
}
std::string	client_credentials::getrecentCmd()
{
    return recentCmd_;
}

std::string client_credentials::GetHostname()
{
    return serversHostname_;
}

void        client_credentials::setFd(int fd)
{
    this->fd_ = fd;
}
void		client_credentials::setUserAuth(int userauth)
{
    this->userAuth_ = userauth;
}
void		client_credentials::setPassValid(int passvalid)
{
    this->passValid_ = passvalid;
}
void    	client_credentials::setNickName(std::string nickname)
{
    this->nickName_ = nickname;
}
void    	client_credentials::setUserName(std::string username)
{
    this->userName_ = username;
}
void    	client_credentials::setRealName(std::string realname)
{
    this->realName_ = realname;
}
void    	client_credentials::setrecentCmd(std::string recentcmd)
{
    this->recentCmd_ = recentcmd;
}
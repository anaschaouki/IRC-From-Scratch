
#include "client.hpp"

Client::Client()
{
	fd_ = -1;
    nickName_ = "*";
    passValid_ = 0;
    userAuth_ = 0;
	ipAddr_ = (char *)"default";
	std::cout << "default client const called" << std::endl;
}

Client::Client(int socket)
{
    char buffer[256];
    fd_ = socket;
    nickName_ = "*";
    passValid_ = 0;
    userAuth_ = 0;
    gethostname(buffer, sizeof(buffer));
    serversHostname_ = buffer;
	ipAddr_ = (char *)"localhost";
	std::cout << "client const called" << std::endl;
}

Client::~Client()
{
	free(ipAddr_);
	 std::cout << "des called" << std::endl;
}

int			Client::getFd()
{
    return fd_;
}
int			Client::getUserAuth()
{
    return userAuth_;
}
int			 Client::getPassValid()
{
    return passValid_;
}
std::string	Client::getNickName()
{
    return nickName_;
}
std::string	Client::getUserName()
{
    return userName_;
}
std::string	Client::getRealName()
{
    return realName_;
}
std::string	Client::getrecentCmd()
{
    return recentCmd_;
}

std::string Client::GetHostname()
{
    return serversHostname_;
}

void        Client::setFd(int fd)
{
    this->fd_ = fd;
}
void		Client::setUserAuth(int userauth)
{
    this->userAuth_ = userauth;
}
void		Client::setPassValid(int passvalid)
{
    this->passValid_ = passvalid;
}
void    	Client::setNickName(std::string nickname)
{
    this->nickName_ = nickname;
}
void    	Client::setUserName(std::string username)
{
    this->userName_ = username;
}
void    	Client::setRealName(std::string realname)
{
    this->realName_ = realname;
}
void    	Client::setrecentCmd(std::string recentcmd)
{
    this->recentCmd_ = recentcmd;
}

void	Client::setChannelsInvitedTo(std::string channelName)
{
	channelsInvitedTo_.push_back(channelName);
}

void		Client::SetIpAddr(sockaddr_in *addrInfo)
{
	char *s = inet_ntoa(addrInfo->sin_addr);
	ipAddr_ = (char *)malloc(strlen(s) + 1);
	strcpy(ipAddr_, s);
	std::cout << "ipAddr_"  << ipAddr_ << std::endl;
}

void		Client::SetCommandBuffer(std::string buffer)
{
	this->commandBuffer_ += buffer;
}

std::string Client::GetCommandBuffer()
{
	return this->commandBuffer_;
}

std::string	Client::GetCommandFromBuffer()
{
	size_t index;
	std::string result;

	index = this->commandBuffer_.find('\n');
	if (index != std::string::npos)
	{
		result = this->commandBuffer_.substr(0, index + 1);
		this->commandBuffer_.erase(0, index + 1);
	}
	return result;
}

char	*Client::GetIpAddr()
{
	return ipAddr_;
}
std::deque<std::string> const& Client::getChannelsInvitedTo() const
{
	return channelsInvitedTo_;
}

void	Client::eraseChannelInvitedTo(std::string channelName)
{
	for (size_t index = 0;index < channelsInvitedTo_.size(); index++)
	{
		if (CapitalizeString(channelsInvitedTo_[index]) == CapitalizeString(channelName))
		{
			channelsInvitedTo_.erase(channelsInvitedTo_.begin() + index);
			break;
		}
	}
}

std::deque<std::string> const & Client::GetChannelsJoined() const
{
	return this->channelsJoined_;
}

bool	ChannelAlreadyJoined(std::deque<std::string> channelsJoined, std::string const &channelName)
{
	std::deque<std::string>::const_iterator	it;

	for (size_t i = 0; i < channelsJoined.size(); i++)
	{
		channelsJoined[i] = CapitalizeString(channelsJoined[i]);
	}

	it = std::find(channelsJoined.begin(), channelsJoined.end(), CapitalizeString(channelName));

	if (it != channelsJoined.end())
		return true;
	return false;
}

void	Client::SetChannelsJoined(std::string channelName)
{
	if (!ChannelAlreadyJoined(this->channelsJoined_, channelName))
		this->channelsJoined_.push_back(channelName);
}

void	Client::EraseChannelJoined(std::string channelName)
{
	for (size_t index = 0; index < channelsJoined_.size(); index++)
	{
		if (CapitalizeString(channelsJoined_[index]) == CapitalizeString(channelName))
		{
			channelsJoined_.erase(channelsJoined_.begin() + index);
			break;
		}
	}
}

void		Client::ClearCommandBuffer()
{
	this->commandBuffer_.clear();
}
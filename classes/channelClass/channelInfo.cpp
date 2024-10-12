
#include "./channelInfo.hpp"

Channel::Channel( std::string const & name )
{
    (void)name;
}
Channel::~Channel()
{
    
}

void    Channel::setChannelUserLimit()
{

}
void    Channel::setChannelName()
{

}
void    Channel::setChannelKey()
{

}
void    Channel::setChannelTopic()
{

}
void    Channel::setChannelMember()
{

}
void    Channel::setChannelModerator()
{

}

size_t		const & Channel::getChannelUserLimit() const
{
    return channelUserLimit_ ;
}
std::string const & Channel::getChannelName() const
{
    return channelName_;
}
std::string const & Channel::getChannelKey() const
{
    return  channelKey_;
}
std::string const & Channel::getChannelTopic() const
{
    return  channelTopic_;
}
std::vector<client_credentials*> const & Channel::getChannelMembers() const
{
    return  channelMembers_;
}
std::vector<client_credentials*> const & Channel::getChannelModerators() const
{
    return  channelModerators_;
}
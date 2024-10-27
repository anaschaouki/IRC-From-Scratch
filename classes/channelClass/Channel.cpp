#include "Channel.hpp"

static size_t	id = 0;

Channel::Channel( std::string const & channelName, std::string const & channelKey ) :	channelName_(channelName),
																						channelKey_(channelKey),
																						channelUserLimit_(-1),
																						channelId_(id++) {
}

Channel::Channel( std::string const & channelName ) :	channelName_(channelName),
														channelUserLimit_(-1),
														channelId_(id++) {
}

Channel::~Channel() {
	//Nothing for the moment
}

size_t	Channel::GetChannelId() const {
	return this->channelId_;
}

int	Channel::GetChannelUserLimit() const {
	return this->channelUserLimit_;
}

std::string const &	Channel::GetChannelName() const {
	return this->channelName_;
}

std::string const &	Channel::GetChannelKey() const {
	return this->channelKey_;
}

std::string const &	Channel::GetChannelTopic() const {
	return this->channelTopic_;
}

const std::vector<Client*>&	Channel::GetChannelMembers() const {
	return this->channelMembers_;
}

const std::vector<Client*>&	Channel::GetChannelModerators() const {
	return this->channelModerators_;
}

void	Channel::SetChannelUserLimit(int userLimit) {
	this->channelUserLimit_ = userLimit;
}

void	Channel::SetChannelTopic(std::string channelTopic) {
	this->channelTopic_ = channelTopic;
}

void	Channel::SetChannelMember(Client *member) {
	if (member)
		this->channelMembers_.insert(this->channelMembers_.end(), member);
	return ;
}

void	Channel::SetChannelModerator(Client *moderator) {
	if (moderator)
		this->channelModerators_.push_back(moderator);
	return ;
}

bool	CheckClientData(Client *client, std::string const & providedKey, std::string const & channelKey)
{
	if (client && client->getUserAuth() == 1)
		if (providedKey == channelKey)
			return true;
	return false;
}

// Will be adjusted later to support moderation purposes, Not used for the moment.
void	Channel::JoinChannel(Client *client, std::string const & providedKey)
{
	if (CheckClientData(client, providedKey, this->channelKey_))
		this->channelMembers_.push_back(client);
}

void	Channel::PartChannel(Client *client)
{
	if (client && client->getUserAuth() == 1)
	{
		for (size_t i = 0; i < this->channelMembers_.size(); i++)
		{
			if (client == channelMembers_[i])
			{
				this->channelMembers_.erase(channelMembers_.begin() + i);
				std::cout << client->getNickName() << " left " << this->channelName_ << "[Channel ID: " << this->channelId_ << "]\n"; // Debug mode
				return ;
			}
		}
		for (size_t i = 0; i < this->channelModerators_.size(); i++)
		{
			if (client == channelModerators_[i])
			{
				this->channelModerators_.erase(channelModerators_.begin() + i);
				std::cout << client->getNickName() << " left " << this->channelName_ << "[Channel ID: " << this->channelId_ << "]\n"; // Debug mode
				return ;
			}
		}
	}
}

void 	Channel::RemoveClientFromChannel(std::string &user)
{
	for (size_t i = 0;i < this->channelMembers_.size(); i++)
	{
		if (this->channelMembers_[i]->getNickName() == user)
			this->channelMembers_.erase(this->channelMembers_.begin() + i);
	}
	for (size_t i = 0;i < this->channelModerators_.size(); i++)
	{
		if (this->channelModerators_[i]->getNickName() == user)
			this->channelModerators_.erase(this->channelModerators_.begin() + i);
	}
}
#include "Channel.hpp"

static size_t	id = 0;

Channel::Channel( std::string const & channelName ) :	channelName_(channelName),
														channelPopulation_(0),
														channelUserLimit_(ULONG_MAX),
														channelId_(id++) ,
														channelActiveModes_(4, false)
{
	std::time_t	creationTime = std::time(NULL);
	std::stringstream stream;
	stream << creationTime;
	stream >> this->channelCreatedAt_;
	this->channelActiveModes_[TOPIC] = true;
}

Channel::~Channel() {
	//Nothing for the moment
}

size_t	Channel::GetChannelId() const
{
	return this->channelId_;
}

std::string	const	Channel::GetChannelUserLimit() const
{
	std::stringstream	stream;
	std::string			strLimit;

	stream << this->channelUserLimit_;
	stream >> strLimit;
	return strLimit;
}

unsigned long	Channel::GetChannelPopulation() const
{
	return this->channelPopulation_;
}

std::string const &	Channel::GetChannelName() const
{
	return this->channelName_;
}

std::string const &	Channel::GetChannelKey() const
{
	return this->channelKey_;
}

std::string const &	Channel::GetChannelTopic() const
{
	return this->channelTopic_;
}

const std::deque<Client*>&	Channel::GetChannelMembers() const
{
	return this->channelMembers_;
}

const std::deque<Client*>&	Channel::GetChannelModerators() const
{
	return this->channelModerators_;
}

const std::deque<bool>&	Channel::GetChannelActiveModes() const
{
	return this->channelActiveModes_;
}

std::string const &	Channel::GetChannelCreatedAt() const
{
	return this->channelCreatedAt_;
}

std::string const &	Channel::GetChannelTopicChangedAt() const
{
	return this->channelTopicChangedAt_;
}

std::string const &	Channel::GetChannelTopicChangedBy() const
{
	return this->channelTopicChangedBy_;
}

void	Channel::SetChannelTopicChangedAt(std::time_t timestamp)
{
	std::stringstream	stream;
	stream << timestamp;
	stream >> this->channelTopicChangedAt_;
}

void	Channel::SetChannelTopicChangedBy(std::string nickname)
{
	this->channelTopicChangedBy_ = nickname;
}

void	Channel::SetChannelKey(std::string channelKey)
{
	this->channelKey_ = channelKey;
}

void	Channel::SetChannelUserLimit(unsigned long userLimit)
{
	this->channelUserLimit_ = userLimit;
}

void	Channel::SetChannelTopic(std::string channelTopic)
{
	this->channelTopic_ = channelTopic;
}

void	Channel::SetChannelMember(Client *member)
{
	if (member)
	{
		member->SetChannelsJoined(this->channelName_);
		member->eraseChannelInvitedTo(this->channelName_);
		this->channelMembers_.insert(this->channelMembers_.end(), member);
		this->channelPopulation_ += 1;
		std::cout << this->channelName_ << " : " << this->channelPopulation_ << std::endl;  // Debug mode
	}
	return ;
}

void	Channel::UnsetChannelMember(size_t index, bool inMode)
{
	if (index < channelMembers_.size())
	{
		if (!inMode)
			channelMembers_[index]->EraseChannelJoined(this->channelName_);
		channelMembers_[index]->eraseChannelInvitedTo(this->channelName_); // Duplicate, flagged for review
		this->channelMembers_.erase(channelMembers_.begin() + index);
		this->channelPopulation_ -= 1;
		std::cout << this->channelName_ << " : " << this->channelPopulation_ << std::endl;  // Debug mode
	}
}

void	Channel::SetChannelModerator(Client *moderator)
{
	if (moderator)
	{
		moderator->SetChannelsJoined(this->channelName_);
		this->channelModerators_.push_back(moderator);
		this->channelPopulation_ += 1;
		std::cout << this->channelName_ << " : " << this->channelPopulation_ << std::endl;  // Debug mode
	}
	return ;
}

void	Channel::UnsetChannelModerator(size_t index, bool inMode)
{
	if (index < channelModerators_.size())
	{
		if (!inMode)
			channelModerators_[index]->EraseChannelJoined(this->channelName_);
		this->channelModerators_.erase(channelModerators_.begin() + index);
		this->channelPopulation_ -= 1;
		std::cout << this->channelName_ << " : " << this->channelPopulation_ << std::endl;  // Debug mode
	}
}

bool	Channel::SetInviteOnlyMode(bool toggle)
{
	if (this->channelActiveModes_[INVITE] != toggle)
	{
		this->channelActiveModes_[INVITE] = toggle;
		std::cout << "Invite only status: " << toggle << '\n'; // Debug mode
		return true;
	}
	return false;
}

bool	Channel::SetTopicRestrictionMode(bool toggle)
{
	if (this->channelActiveModes_[TOPIC] != toggle)
	{
		this->channelActiveModes_[TOPIC] = toggle;
		std::cout << "Topic restriction status: " << toggle << '\n'; // Debug mode
		return true;
	}
	return false;
}

bool	Channel::SetKeyRequiredMode(bool toggle)
{
	if (this->channelActiveModes_[KEY] != toggle)
	{
		this->channelActiveModes_[KEY] = toggle;
		std::cout << "Key required status: " << toggle << '\n'; // Debug mode
		std::cout << "Key: " << this->channelKey_ << '\n';
		return true;
	}
	return false;
}

bool	Channel::SetChannelLimitMode(bool toggle)
{
	if (this->channelActiveModes_[U_LIMIT] != toggle)
	{
		this->channelActiveModes_[U_LIMIT] = toggle;
		std::cout << "Channel limit status: " << toggle << '\n'; // Debug mode
		std::cout << "User Limit: " << this->channelUserLimit_ << '\n';
		return true;
	}
	return false;
}

/*
Sends the following replies upon successful join
JOIN_MSG - RPL_TOPIC - RPL_TOPICWHOTIME - RPL_NAMERPLY - RPL_ENDOFNAMES
*/
void	SendJoinReplies(Client *client, Channel *channel)
{
	std::string	joinMessage;
	std::string	namesReply;
	std::string	endOfNames;

	// 1- JOIN_MSG
	joinMessage = COL + client->getNickName() + "!~" + client->getUserName() + '@' + client->GetIpAddr() + SPACE + "JOIN" + SPACE + channel->GetChannelName() + CRLF;
	BroadcastReplyMembers(*channel, joinMessage);
	// 2- RPL_TOPIC + RPL_TOPICWHOTIME
	if (!channel->GetChannelTopic().empty())
	{
		SendReply(client, RPL_TOPIC(client->GetHostname(), client->getNickName(), channel->GetChannelName(), channel->GetChannelTopic()));
		// SendReply(*client, RPL_TOPICWHOTIME(client->GetHostname(), client->getNickName(), channel->GetChannelTopicChangedBy(), channel->GetChannelTopicChangedAt(), channel->GetChannelName()));
	}
	// 3- RPL_NAMREPLY (hardcoded, cannot put it in macro) -- Most of the following code deals with formatting the reply --
	namesReply = COL + client->GetHostname() + " 353 " + client->getNickName() + " = " + channel->GetChannelName() + SPACE + COL;
	for (size_t i = 0; i < channel->GetChannelModerators().size(); i++)
	{
		namesReply += ('@' + channel->GetChannelModerators()[i]->getNickName());
		if (i < channel->GetChannelModerators().size() - 1)
			namesReply += SPACE;
	}
	if (!channel->GetChannelModerators().empty())
		namesReply += SPACE;
	for (size_t i = 0; i < channel->GetChannelMembers().size(); i++)
	{
		namesReply += channel->GetChannelMembers()[i]->getNickName();
		if (i < channel->GetChannelMembers().size() - 1)
			namesReply += SPACE;
	}
	namesReply += CRLF;
	SendReply(client, namesReply);
	// 4- RPL_ENDOFNAMES
	endOfNames = COL + client->GetHostname() + " 366 " + client->getNickName() + SPACE + channel->GetChannelName() + SPACE + COL + "End of NAMES list" + CRLF;
	SendReply(client, endOfNames);
	return ;
}

void	Channel::JoinChannelAsModerator(Client *client)
{
	this->SetChannelModerator(client);
	SendJoinReplies(client, this);
}

// Joins a client to a channel when a key is not needed.
void	Channel::JoinChannel(Client *client)
{
	if (this->channelPopulation_ >= CHANLIMIT)
	{
		// Error reply 471
		SendError(client, ERR_CHANNELISFULL(client->GetHostname(), client->getNickName(), this->channelName_));
		return ;
	}
	if (this->channelActiveModes_[U_LIMIT] == true)
	{
		if (this->channelPopulation_ < this->channelUserLimit_)
			this->SetChannelMember(client);
		else
		{
			// Error reply 471
			SendError(client, ERR_CHANNELISFULL(client->GetHostname(), client->getNickName(), this->channelName_));
			std::cout << "Cannot join channel : Channel exceeded the limit permitted\n";
			return ;
		}
	}
	else
		this->SetChannelMember(client);
	SendJoinReplies(client, this);
	std::cout << client->getNickName() << " joined " << this->channelName_ << "[ Channel ID: " << this->channelId_ << " ]\n"; // Debug mode
}

// Joins a client to a channel when a key is needed.
void	Channel::JoinChannel(Client *client, std::string const & providedKey)
{
	if (this->channelPopulation_ >= CHANLIMIT)
	{
		// Error reply 471
		SendError(client, ERR_CHANNELISFULL(client->GetHostname(), client->getNickName(), this->channelName_));
		return ;
	}
	if (providedKey != this->channelKey_)
	{
		// Error reply 475
		SendError(client, ERR_BADCHANNELKEY(client->GetHostname(), client->getNickName(), this->channelName_));
		return ;
	}
	if (this->channelActiveModes_[U_LIMIT] == true)
	{
		if (this->channelPopulation_ < this->channelUserLimit_)
			this->SetChannelMember(client);
		else
		{
			// Error reply 471
			SendError(client, ERR_CHANNELISFULL(client->GetHostname(), client->getNickName(), this->channelName_));
			return ;
		}
	}
	else
		this->SetChannelMember(client);
	SendJoinReplies(client, this);
	std::cout << client->getNickName() << " joined " << this->channelName_ << "[ Channel ID: " << this->channelId_ << " ]\n"; // Debug mode
}

void	Channel::PartChannel(Client *client)
{
	std::string	partMessage;

	partMessage = COL + client->getNickName() + "!~" + client->getUserName() + '@' + client->GetIpAddr() + " PART " + this->GetChannelName() + CRLF;
	if (client && client->getUserAuth() == 1)
	{
		for (size_t i = 0; i < this->channelMembers_.size(); i++)
		{
			if (client == channelMembers_[i])
			{
				BroadcastReplyMembers(*this, partMessage);
				this->UnsetChannelMember(i, false);
				std::cout << client->getNickName() << " left " << this->channelName_ << "[Channel ID: " << this->channelId_ << "]\n"; // Debug mode
				return ;
			}
		}
		for (size_t i = 0; i < this->channelModerators_.size(); i++)
		{
			if (client == channelModerators_[i])
			{
				BroadcastReplyMembers(*this, partMessage);
				this->UnsetChannelModerator(i, false);
				std::cout << client->getNickName() << " left " << this->channelName_ << "[Channel ID: " << this->channelId_ << "]\n"; // Debug mode
				return ;
			}
		}
	}
}

#pragma once

#include "../../irc.hpp"

class Channel
{
public:
    std::string name;
    std::string password;
    std::string topic;
    size_t usr_limit;
    std::vector<std::string> clients;    // nickname on irc server cant be changed thus knowing chkon li mjoini
    std::vector<std::string> moderators; // mods settings anzidhom f class dyal client hadi atholdi gha nickname (for now)
    Channel();
    ~Channel();
};

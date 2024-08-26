
#include "../irc.hpp"

int try_commands(std::vector<Channel> &channel_list, client_credentials &client, std::string command)
{
    (void)channel_list;
    std::string cmd;
    std::stringstream buffer(command);
    getline(buffer, cmd, ' ');
    for (size_t i = 0; i < cmd.size(); i++)
        cmd[i] = toupper(cmd[i]);
    if ("JOIN" == cmd)
        join_cmd(command, channel_list, client);
    else
        return -1;
    return 0;
}
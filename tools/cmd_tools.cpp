
#include "../irc.hpp"

int try_commands(std::vector<Channel> &channel_list, client_credentials &client, std::string command)
{
    (void)channel_list;
    std::string cmd;
    std::stringstream buffer(command);

    if (client.user_auth == 0)
        return (error_handler(client, 451));
    getline(buffer, cmd, ' ');
    client.recent_cmd = cmd;
    client.recent_cmd[client.recent_cmd.length() - 1] = 0;
    for (size_t i = 0; i < cmd.size(); i++)
        cmd[i] = toupper(cmd[i]);
    if ("JOIN" == cmd)
        join_cmd(command, channel_list, client);
    else
        error_handler(client, 421);
    return 0;
}
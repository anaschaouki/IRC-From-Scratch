
#include "../irc.hpp"

int try_auth_commands(std::vector<client_credentials> &client_cred, int index, std::string cmd, ServerInfo &server_info)
{
    char c;
    std::string cmd_res;
    size_t i = 0;
    while (i < cmd.size() && cmd[i] != ' ' && cmd[i] != '\n' && cmd[i] != ':')
    {
        cmd_res += cmd[i];
        i++;
    }
    i = 0;
    while (i < cmd_res.size())
    {
        c = toupper(cmd_res[i]);
        cmd_res[i] = c;
        i++;
    }
    if (cmd_res == "NICK")
        return (nick(client_cred, cmd, index));
    if (cmd_res == "USER")
        return (user(client_cred, cmd, index));
    if (cmd_res == "PASS")
        return (pass(client_cred, cmd, index, server_info));
    return -1;
}

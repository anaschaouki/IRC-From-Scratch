
#include "../irc.hpp"

// bascially creating a new client
int add_client(std::vector<struct pollfd> &fd_list, std::vector<client_credentials> &client_cred, int listen_socket)
{
    struct pollfd new_client;
    struct sockaddr_in *addr_info;
    socklen_t addr_size = sizeof addr_info;

    // MIRROOOOO
    new_client.fd = accept(listen_socket, (struct sockaddr *)&addr_info, &addr_size);
    new_client.events = POLLIN;
    fd_list.push_back(new_client);
    client_cred.push_back(new_client.fd);
    return 0;
}

int remove_client(std::vector<struct pollfd> &fd_list, std::vector<client_credentials> &client_cred, int index)
{
    std::vector<struct pollfd>::iterator iter;
    std::vector<client_credentials>::iterator iter_c;

    iter = fd_list.begin() + (index);
    iter_c = client_cred.begin() + index;
    fd_list.erase(iter);
    client_cred.erase(iter_c);
    return 0;
}
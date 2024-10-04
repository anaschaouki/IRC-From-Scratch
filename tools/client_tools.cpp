
#include "../irc.hpp"

// bascially creating a new client
int add_client(ServerInfo &server_info, std::vector<client_credentials> &client_cred, int listen_socket)
{
    struct pollfd new_client;
    struct sockaddr_in *addr_info;
    socklen_t addr_size = sizeof addr_info;

    // MIRROOOOO
    new_client.fd = accept(listen_socket, (struct sockaddr *)&addr_info, &addr_size);
    new_client.events = POLLIN;
    server_info.setFdList(new_client);
    client_cred.push_back(new_client.fd);
    return 0;
}

int remove_client(ServerInfo &server_info, std::vector<client_credentials> &client_cred, int index)
{
    
    std::vector<client_credentials>::iterator iter_c;

   
    iter_c = client_cred.begin() + index;
   
    client_cred.erase(iter_c);
    server_info.removeFd(index);
    return 0;
}
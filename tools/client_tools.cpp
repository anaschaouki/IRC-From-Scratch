
#include "../irc.hpp"

// bascially creating a new client
int AddClient(Server &server, std::deque<Client> &clients)
{
    struct pollfd newClient;
    struct sockaddr_in *addr_info;
    socklen_t addr_size = sizeof addr_info;
    newClient.fd = accept(server.getListenSocket(), (struct sockaddr *)&addr_info, &addr_size);
    newClient.events = POLLIN;
    server.setFdList(newClient);
	Client client(newClient.fd);
    clients.push_back(client);
    return 0;
}

int RemoveClient(Server &server, std::deque<Client> &client, std::vector<Channel> &channels, int index)
{
    
    std::deque<Client>::iterator iter_c;

   
    iter_c = client.begin() + index;
	(void)channels;   
    client.erase(iter_c);
    server.removeFd(index);
    return 0;
}

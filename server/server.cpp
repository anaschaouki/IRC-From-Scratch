
#include "../irc.hpp"

int launch_server_loop(ServerInfo &server_info, std::vector<client_credentials> &client_cred)
{
    int status;
    int recv_ret;
    std::vector<Channel> channel_list;

    status = 0;
    recv_ret = 0;
    ssize_t len = strlen(server_info.greetings_message);
    while (true)
    {
        // ghayarha lmiro
        // status = poll(&server_info.fd_list[0], server_info.fd_list.size(), 5000);
        status = poll(&server_info.fd_list[0], server_info.fd_list.size(), -1);
        if (status == -1 || status == 0)
            perror("poll");
        else if (server_info.fd_list[0].revents & POLLIN)
        {
            // create a client and added to the vector of clients
            add_client(server_info.fd_list, client_cred, server_info.ListenSocket);
            puts("client created");

            // sending greetings message :[]
            // send b7al write sir lmiirooo
            if (send((server_info.fd_list.end() - 1)->fd, server_info.greetings_message, len, 0) != len)
            {
                std::cerr << "Greeting Message Failed To Send For " << (server_info.fd_list.end() - 2)->fd << " !" << std::endl;
            }
            std::cout << "Greeting Message sent !" << std::endl;
        }
        // hna kan loopiw 3la ga3 clients nchofo
        // if someone disconnected or sent a message
        for (size_t i = 1; i < server_info.fd_list.size(); i++)
        {
            // If the POLLIN bit is set in the revents field, the condition will evaluate to true, meaning that the
            // file descriptor is ready for reading -the web
            if (server_info.fd_list[i].revents & POLLIN)
            {
                recv_ret = recv(server_info.fd_list[i].fd, &server_info.Buffer, 1024, 0);
                // hadi obvious 7ayd 3lia
                if (recv_ret == 0)
                {
                    std::cout << "Socket number " << server_info.fd_list[i].fd << " disconnected." << std::endl;
                    close(server_info.fd_list[i].fd);
                    remove_client(server_info.fd_list, client_cred, i);
                }
                else
                {
                    server_info.Buffer[recv_ret] = 0;
                    ssize_t buflen = strlen(server_info.Buffer);
                    // hna kanchof wach jereb chi authentication command such as nick user or passwd
                    //  normalmo client kaysift hadchi auto b7al limechat ama laknti mkonikti b nc
                    //  ghadirhom manually unless madrtihomch kamlin  you got no access lserver commands lakhrin
                    //  if success ghayarha
                    // hna check if auth see lakano creds khawin
                    if (try_auth_commands(client_cred, i, server_info.Buffer, server_info) == 0)
                        continue;
                    else if (try_commands(channel_list, client_cred[i], server_info.Buffer) == 0 && client_cred[i].user_auth == 1)
                        continue;
                    // else sift l client li sift message lraso (channels cum in soon)
                    if (send(server_info.fd_list[i].fd, server_info.Buffer, buflen, 0) != buflen)
                    {
                        std::cerr << "recieved message cant be sent back !" << std::endl;
                        exit(-1);
                    }
                    std::cout << "recieved message sent for " << server_info.fd_list[i].fd << " back !" << std::endl;
                    std::cout << "recieved message sent for " << server_info.Buffer << std::endl;
                }
            }
        }
    }
}

int launch_server(char **av)
{
    // sir l classes folder w irc.hpp hh
    ServerInfo server_info(av[2], av[1]);
    std::vector<client_credentials> client_cred;

    // need the lenght of the string sent since send() if successful
    // return the lenght of the string thus compare the return with the lenght to ensure it was successful
    //( ＾◡＾)っ✂╰⋃╯

    // 3la wed return values
    int status = 0;

    // bind asidi katchd lk port number li bghitih w katrd socket responsible 3lih
    // hence the name bind is more like a slave trader
    // the port is a slave w bind 9iydato lih socket f mo9ata3a
    if (bind(server_info.ListenSocket, (sockaddr *)server_info.ServerIp, sizeof(*server_info.ServerIp)) == -1)
    {
        std::cout << "Socket Binding Failed !" << std::endl;
        perror("error");
        exit(-1);
    }

    // siir lmiro ghayarha
    status = listen(server_info.ListenSocket, 5);
    if (status != 0)
    {
        std::cout << "listen Failed !" << std::endl;
        exit(-1);
    }

    // vector dyal class dyal clients aka clientinfo kanzido fiha
    // awal socket li howa lboss
    client_cred.push_back(server_info.ListenSocket);
    status = launch_server_loop(server_info, client_cred);
    return (status);
}

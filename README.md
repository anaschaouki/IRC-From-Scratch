# IRC Server From Scratch

A fully functional IRC (Internet Relay Chat) server implemented in C++98, following the RFC 1459 standard.  
Developed as part of the 42 School curriculum.

---

## Project Overview

The goal of ft_irc is to create an IRC server that can handle multiple clients, channels, and commands using the TCP/IP protocol.  
It must be compatible with standard IRC clients such as irssi, WeeChat, or Netcat, and follow the specifications outlined in [RFC 1459](https://datatracker.ietf.org/doc/html/rfc1459).

---

## Features

- TCP/IP socket communication  
- Multiple simultaneous client connections  
- Nickname, user, and channel management  
- Operator privileges and authentication  
- Channel modes, topics, and permissions  
- Private messages and broadcasts  
- Compatible with standard IRC clients

---

## Getting Started

### Requirements
- C++98 compiler (e.g., `clang++` or `g++`)
- Make
- Linux or macOS environment

---

### Compilation

```bash
make
This will generate the ircserv executable.

Usage
bash
Copy code
./ircserv <port> <password>
<port> — The port number the server will listen on

<password> — The password clients must provide to connect

Example:

bash
Copy code
./ircserv 6667 mypass123
Connecting to the Server
You can use any standard IRC client, such as:

Using Netcat
bash
Copy code
nc localhost 6667
Using irssi
bash
Copy code
irssi -c myserver -p 6667 -w mypass123
Using WeeChat
bash
Copy code
/weconnect localhost/6667 -password=mypass123
Commands Implemented
Command	Description
NICK	Set or change nickname
USER	Register a new user
JOIN	Join a channel
PART	Leave a channel
PRIVMSG	Send a private message
NOTICE	Send a notice message
KICK	Kick a user from a channel
INVITE	Invite a user to a channel
TOPIC	Set or view the channel topic
MODE	Change user or channel modes
QUIT	Disconnect from the server
PING / PONG	Keep connection alive

Architecture Overview
The server is built using an event-driven model with non-blocking sockets and poll() to handle multiple clients efficiently.

Core Components
Server: Handles socket setup, listening, and client connections.

Client: Manages user state, authentication, and message parsing.

Channel: Manages channel users, modes, and topic.

Command Parser: Parses and executes IRC commands.

Replies: Generates RFC-compliant responses.

Testing
You can test with multiple clients simultaneously:

bash
Copy code
# Terminal 1
./ircserv 6667 pass123

# Terminal 2
nc localhost 6667
NICK user1
USER user1 0 * :User One
JOIN #chat
PRIVMSG #chat :Hello everyone!

License
This project is part of the 42 School curriculum and is distributed for educational purposes only.
You are free to explore, learn, and improve upon it.

References
RFC 1459 - Internet Relay Chat Protocol

Beej's Guide to Network Programming

C++ Sockets Programming

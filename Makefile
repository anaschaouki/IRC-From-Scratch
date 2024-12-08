SRCS = ./srcs/main.cpp ./server/server.cpp ./tools/tools.cpp ./tools/auth_tools.cpp ./tools/client_tools.cpp \
		./tools/cmd_tools.cpp ./classes/serverClass/server.cpp ./classes/clientClass/client.cpp \
		./auth/nick.cpp ./auth/user.cpp ./auth/pass.cpp ./commands/join.cpp ./commands/mode.cpp \
		./commands/privmsg.cpp ./commands/topic.cpp ./commands/kick.cpp ./commands/invite.cpp \
		./commands/part.cpp ./classes/channelClass/Channel.cpp
HEADER = ./irc.hpp ./numericReplies.hpp ./classes/serverClass/server.hpp ./classes/channelClass/Channel.hpp ./classes/clientClass/client.hpp ./numericReplies.hpp
NAME = ircserv
OBJ= $(SRCS:.cpp=.o)
RM= rm -f
FLAGS= -Wall -Wextra -Werror -std=c++98 -fsanitize=address -g3

all: $(NAME)

$(NAME):$(OBJ)
	c++ $(FLAGS) $(OBJ) -o $(NAME)
	
%.o : %.cpp $(HEADER)
	c++ $(FLAGS) -c $< -o $@
	
clean :
	$(RM) $(OBJ)

fclean : clean
	$(RM) $(NAME)

re : fclean all 

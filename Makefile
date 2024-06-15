SRCS = ./srcs/server.cpp ./srcs/tools.cpp ./classes/ServerInfo.cpp ./classes/ClientInfo.cpp ./commands/nick.cpp ./commands/user.cpp ./commands/pass.cpp
HEADER = irc.hpp
NAME = ircserv
OBJ= $(SRCS:.cpp=.o)
RM= rm -f
FLAGS= -Wall -Wextra -Werror -std=c++98 -fsanitize=address -g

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

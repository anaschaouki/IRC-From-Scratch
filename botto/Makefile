BOTSRCS =  ./bot.cpp ./botFactory.cpp ./botMain.cpp
BOTHEADER = ./bot.hpp
BOTNAME = bot
RM= rm -f
FLAGS= -Wall -Wextra -Werror -std=c++98
BOTOBJ= $(BOTSRCS:.cpp=.o)

all: $(BOTNAME)

$(BOTNAME):$(BOTOBJ)
	c++ $(FLAGS) $(BOTOBJ) -o $(BOTNAME)
	
%.o : %.cpp $(BOTHEADER)
	c++ $(FLAGS) -c $< -o $@
	
clean :
	$(RM) $(BOTOBJ)


fclean : clean
	$(RM) $(BOTNAME)

re : fclean all
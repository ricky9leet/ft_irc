CPP     = c++
RM      = rm -rf
FLAGS   = -g3 -O0 #-fsanitize=address #-Wall -Wextra -Werror -std=c++98
SRC     = main.cpp Server.cpp Client.cpp authentication.cpp privatemsg.cpp Topic.cpp\
		../join/join.cpp ../channel/Channel.cpp Mode.cpp ../invite/invite.cpp ../kick/kick.cpp
OBJ     = $(SRC:.cpp=.o)
NAME    = ircserv
HEADERS = Server.hpp Client.hpp Errors.hpp ../channel/Channel.hpp ../invite/invite.hpp ../kick/kick.hpp

all: $(NAME)

$(NAME): $(OBJ) $(HEADERS)
	$(CPP) $(FLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp $(HEADERS)
	$(CPP) $(FLAGS) -c $< -o $@

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re

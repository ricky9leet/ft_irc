CPP     = c++
RM      = rm -rf
FLAGS   = -fsanitize=address #-Wall -Wextra -Werror -std=c++98
SRC     = main.cpp Server.cpp Client.cpp authentication.cpp privatemsg.cpp ../join/join.cpp ../channel/Channel.cpp
OBJ     = $(SRC:.cpp=.o)
NAME    = ircserv
HEADERS = Server.hpp Client.hpp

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

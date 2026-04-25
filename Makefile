CPP     = c++
RM      = rm -rf

FLAGS   = -std=c++98 #-Wall -Wextra -Werror
SRC     = server/Server.cpp server/main.cpp channel/Channel.cpp join/join.cpp server/Client.cpp invite/invite.cpp kick/kick.cpp server/authentication.cpp
OBJ     = $(SRC:.cpp=.o)
NAME    = ircserv
HEADERS = server/Server.hpp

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

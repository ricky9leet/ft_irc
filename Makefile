CPP     = c++
RM      = rm -rf
FLAGS   = -Wall -Wextra -Werror -std=c++98
SRC     = #3mer ajemi
OBJ     = $(SRC:.cpp=.o)
NAME    = ircserv
HEADERS = #3mer ajemi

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

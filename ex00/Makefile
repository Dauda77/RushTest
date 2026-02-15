
NAME = rush-02

# our source files

SRC = src/main.c src/ft_util.c src/ft_rush02.c

# making OBJS to link all our sourcefiles together. stores them and makes them .o files and executable

OBJS = $(SRC:.c=.o)

# important commands we need

CC = gcc
RM = rm -f
CTEST = -Wall -Wextra -Werror

# the .c.o is a pattern rule, tells the computer to build a .o file from a .c file
.c.o:
	$(CC) $(CTEST) -I includes -c $< -o $(<:.c=.o)

$(NAME): $(OBJS)
	$(CC) $(CTEST) $(OBJS) -o $(NAME)

# when makefile is called without arguements
all: $(NAME)

# cleans the .o files
clean:
	$(RM) $(OBJS)

# cleans all our files and the rush-02
 
fclean: 
	clean 
	$(RM) $(NAME)

# cleans all files and creates them again

re: fclean all



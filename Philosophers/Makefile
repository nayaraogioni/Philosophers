NAME = philo

CC = gcc
CFLAGS = -Wall -Wextra -Werror -pthread

SRC_DIR = src
INC_DIR = include

SRC_FILES = arg_check.c desync_and_clean.c dinner.c getters_setters.c init.c main.c monitor.c utils.c utils_2.c write.c thinking.c

SRCS = $(addprefix $(SRC_DIR)/, $(SRC_FILES))

INCLUDES =	-I$(INC_DIR)

OBJS =	$(SRCS:.c=.o)

all:	$(NAME)

debug:
	clang -Wall -Wextra -Werror -fsanitize=thread -g -O1 -pthread $(INCLUDES) $(SRCS) -o $(NAME)

$(NAME):	$(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o:	%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean:	clean
	rm -f $(NAME)

re:	fclean all

.PHONY:	all clean fclean re

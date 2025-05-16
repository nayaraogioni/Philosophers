# Nome do programa
NAME = philo

# Compilador e flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror -pthread -fsanitize=thread 

# Diretórios
SRC_DIR = src
INC_DIR = include

# Arquivos fonte
SRC_FILES = arg_check.c desync_and_clean.c dinner.c getters_setters.c init.c main.c monitor.c utils.c utils_2.c write.c
SRCS = $(addprefix $(SRC_DIR)/, $(SRC_FILES))

# Arquivo de cabeçalho
INCLUDES =	-I$(INC_DIR)

# Objetos
OBJS =	$(SRCS:.c=.o)

# Regras
all:	$(NAME)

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

NAME = philo
CC = cc
CFLAGS = -Wall -Wextra -Werror
GFLAGS = -lpthread
RM = rm -rf

SRC = philo.c utils.c init.c philo_2.c

OBJ = ${SRC:.c=.o}

all: ${NAME}

${NAME}: ${OBJ}
	${CC} ${CFLAGS} $(GFLAGS) ${OBJ} -o ${NAME}

clean:
	${RM} ${OBJ}

fclean: clean
	${RM} ${NAME}

re: fclean all

.PHONY: all fclean clean re
.SECONDARY:

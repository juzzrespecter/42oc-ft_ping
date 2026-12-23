.PHONY: all clean fclean debug re deploy

SRC := ping.c

OBJ_DIR := obj/
OBJ     := ${SRC:%.c=${OBJ_DIR}%.o}

INC_DIR := include

vpath %.c src

CFLAGS := -Wall -Werror -Wextra
NAME := ft_ping

RM := rm -rfv
MKDIR := mkdir -pv

all: ${NAME}

${NAME}: ${OBJ}
	${CC} ${CFLAGS} $< -o $@

${OBJ_DIR}%.o: %.c | ${OBJ_DIR}
	${CC} ${CFLAGS} $< -c -o $@ -I${INC_DIR}

${OBJ_DIR}:
	${MKDIR} $@

clean:
	${RM} ${NAME}

fclean: clean
	${RM} ${OBJ}

re: fclean all

deploy:
	docker build -t ft_ping .
	docker run --rm -it -v .:/opt ft_ping bash
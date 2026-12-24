.PHONY: all clean fclean debug re deploy

BUILD ?= build/debug
BIN   := ${BUILD}/ft_ping

SRC := ping.c

OBJ_DIR ?= ${BUILD}/obj/
OBJ     ?= ${SRC:%.c=${OBJ_DIR}%.o}

INC_DIR := include

vpath %.c src

CC		?= gcc
CFLAGS	?= -Wall -Werror -Wextra
LDFLAGS	?=
SAN		:= -fsanitize=address

RM := rm -rfv
MKDIR := mkdir -pv


all: ${BIN}

${BIN}: ${OBJ} | ${BUILD}
	${CC} ${LDFLAGS} $< -o $@

${OBJ_DIR}%.o: %.c | ${OBJ_DIR}
	${CC} ${CFLAGS} $< -c -o $@ -I${INC_DIR}

${OBJ_DIR}:
	${MKDIR} $@

${BUILD}: ; ${MKDIR} $@

clean:
	${RM} ${NAME}

fclean: clean
	${RM} ${OBJ}

re: fclean all

debug:
	${MAKE} all BUILD=release/debug \
		CFLAGS="${CFLAGS} -g3 -O0 -fno-omit-frame-pointer ${SAN}" \
		LDFLAGS="${SAN}"

deploy:
	docker build -t ft_ping .
	docker run --rm -it -v .:/opt ft_ping bash
# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/24 11:22:31 by gyoong            #+#    #+#              #
#    Updated: 2026/11/24 11:22:31 by gyoong           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= codexion

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread

HEADER		= codexion.h

SRCS		= main.c \
			  parsing.c \
			  error.c \
			  init.c \
			  time.c \
			  log.c \
			  clean.c \
			  simulation_init.c \
			  heap.c \
			  dongle_take.c \
			  dongle_release.c \
			  routine.c \
			  monitor.c


OBJS		= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
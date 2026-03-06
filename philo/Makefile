# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/16 22:12:23 by djang             #+#    #+#              #
#    Updated: 2025/04/16 22:12:25 by djang            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = philo

SRCS = dinner.c dinner2.c getter_setter.c init.c main.c monitoring.c \
parsing.c sync_utils.c utils.c write.c

OBJS = $(SRCS:%.c=%.o)

CFLAGS = -Wall -Wextra -Werror

all : $(NAME)
$(NAME) : $(OBJS) philo.h
	cc $(CFLAGS) $(OBJS) -o $(NAME)

%.o : %.c
	cc $(CFLAGS) -c $< -o $@

clean :
	rm -f $(OBJS)

fclean :
	make clean
	rm -f $(NAME)

re :
	make fclean
	make all

.PHONY : all clean fclean re
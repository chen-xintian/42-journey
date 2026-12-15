# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: chenx <chenx@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/27 10:17:46 by chenx             #+#    #+#              #
#    Updated: 2026/12/15 14:29:14 by chenx            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= libftprintf.a
CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		= ft_printf.c handle_basic.c handle_numeric.c handlers.c
BONUS_SRCS	= ft_printf_bonus.c handle_basic_bonus.c handle_numeric_bonus.c \
			  handlers_bonus.c flags_bonus.c handle_flags_bonus.c \
			  pad_bonus.c

ifdef WITH_BONUS
OBJS		= $(BONUS_SRCS:.c=.o)
MODE		= .mode_bonus
else
OBJS		= $(SRCS:.c=.o)
MODE		= .mode_mandatory
endif

all: $(NAME)

bonus:
	@$(MAKE) WITH_BONUS=1 all

$(NAME): $(OBJS) $(MODE)
	rm -f $(NAME)
	ar rcs $(NAME) $(OBJS)

$(MODE):
	@rm -f .mode_mandatory .mode_bonus
	@touch $@

%.o: %.c ft_printf.h ft_printf_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SRCS:.c=.o) $(BONUS_SRCS:.c=.o)

fclean: clean
	rm -f $(NAME) .mode_mandatory .mode_bonus

re: fclean all

.PHONY: all bonus clean fclean re

# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/23 11:10:05 by lverschu          #+#    #+#              #
#    Updated: 2026/03/23 12:11:06 by lverschu         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

VAL = valgrind
LEAKS = -s --leak-check=full --show-leak-kinds=all
SUPP = --suppressions=readline.supp

CC = cc -Werror -Wextra -Wall -g3

LIBS = -lreadline

SRC = main.c\
	exit.c\

OBJ = $(SRC:%.c=%.o)

all :
	$(CC) $(SRC) $(LIBS) -o $(NAME)

clean :
	rm -f $(OBJ)


fclean : clean
	rm -f $(NAME)

re : fclean all
	
val :
	$(VAL) $(LEAKS) $(SUPP) ./$(NAME)

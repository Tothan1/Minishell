# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lverschu <lverschu@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/02 20:19:10 by lverschu          #+#    #+#              #
#    Updated: 2026/04/08 14:59:34 by lverschu         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = lexx

VAL = valgrind
LEAKS = -s --leak-check=full --show-leak-kinds=all
SUPP = --suppressions=../readline.supp

CC = cc -Werror -Wextra -Wall -g3

LIBS = -lreadline



all :
	$(CC) *.c $(LIBS) -o $(NAME)

val : $(NAME)
	$(VAL) $(LEAKS) $(SUPP) ./$(NAME)


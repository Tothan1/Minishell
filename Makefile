# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: tle-rhun <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/23 11:10:05 by lverschu          #+#    #+#              #
#    Updated: 2026/06/05 16:48:06 by tle-rhun         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

VAL = valgrind
LEAKS = -s --leak-check=full --show-leak-kinds=all --track-fds=yes --track-origins=yes
SUPP = --suppressions=$(PWD)/readline.supp
INCLUDE = -I $(LIBFT_DIR)

D_START = ./start/
D_LEX =  ./lexing/
D_EXEC = ./exec/
D_OBJ = ./object/

CC = cc -Werror -Wextra -Wall -g3

LIBS = -lreadline

 
SRC =	$(D_START)exit.c\
	$(D_EXEC)env.c\
	$(D_EXEC)liste_utils.c\
	$(D_EXEC)parsing.c\
	$(D_EXEC)built_in_commands.c\
	$(D_EXEC)built_in_commands2.c\
	$(D_EXEC)error.c\
	$(D_EXEC)here_doc2.c\
	$(D_EXEC)signaux.c\
	$(D_EXEC)process.c\
	$(D_EXEC)process_utils.c\
	$(D_EXEC)redirection.c\
	$(D_EXEC)execve.c\
	$(D_EXEC)here_doc_helper.c\
	$(D_EXEC)here_doc.c\
	$(D_EXEC)t_input_utils.c\
	$(D_LEX)cleaner.c\
	$(D_LEX)command_maker.c\
	$(D_LEX)constructer.c\
	$(D_LEX)lexx_checker.c\
	$(D_LEX)lexxing_main.c\
	$(D_LEX)tokenizer.c\
	$(D_LEX)utils_skip.c\
	$(D_LEX)utils_token_maker.c\
	$(D_LEX)utils_what_is.c\
	$(D_LEX)utils_what_is_2.c\
	$(D_LEX)utils.c\
	$(D_LEX)expander.c\
	$(D_LEX)command_helper.c\
	$(D_LEX)expander_helper.c\
	$(D_LEX)expander_helper_2.c\
	$(D_START)main.c

OBJS = $(SRC:.c=.o)

all: $(NAME) PRINT

$(NAME): $(OBJS) $(LIBFT)
	@$(CC) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME)

%.o: %.c
	@$(CC) $(INCLUDE) -c $< -o $@ -g3

good : all clean
	@$(MAKE) -C $(LIBFT_DIR) all clean
$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)


clean:
	rm -f $(OBJS)
	@$(MAKE) -C $(LIBFT_DIR) clean


fclean: clean
	rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all
	@$(MAKE) -C $(LIBFT_DIR) re
val :
	@$(VAL) $(LEAKS) $(SUPP) ./$(NAME)

PRINT :
	@echo $(NAME) ✅

.PHONY : all fclean clean re val good PRINT
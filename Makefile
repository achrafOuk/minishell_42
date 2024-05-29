# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aoukouho <aoukouho@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/05/29 14:44:06 by aoukouho          #+#    #+#              #
#    Updated: 2024/05/29 16:46:09 by aoukouho         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc

CFLAGS = -Wall -Wextra -Werror -g


FILES = builtins/cd.c builtins/echo.c builtins/env.c builtins/exit.c builtins/pwd.c clean_memory/gc.c env_ops/env_ops.c env_ops/export.c env_ops/nodes_manage.c execution/execution.c execution/execution_utils.c expanding/expading_utils2.c expanding/expanders_utils.c expanding/remove_quotes.c expanding/remove_quotes2.c main.c parser/nodes_manage.c parser/parser.c syntax_error/syntax_checker.c tokenizer/join.c tokenizer/js_split.c tokenizer/nodes_manage.c tokenizer/tokenize.c tokenizer/tokenizer.c tree/build_tree.c tree/build_tree2.c tree/find_operations.c tree/travel_tree.c tree/tree.c utils/check_double_token.c utils/envcmp.c utils/ft_2dlen.c utils/ft_calloc.c utils/ft_error.c utils/ft_isalpha.c utils/ft_isdigit.c utils/ft_putstr.c utils/ft_split.c utils/ft_strcmp.c utils/ft_strdup.c utils/ft_strjoin.c utils/ft_strlen.c utils/ft_strncmp.c utils/ft_strstr.c utils/ft_substr.c utils/ft_swap.c utils/get_val_var.c utils/is_between.c utils/is_inside_q.c utils/ranger.c utils/valid_ident.c

OBJS = $(FILES:.c=.o)

HEADERS = builtins/builtins.h clean_memory/clean_memory.h env_ops/env_ops.h expanding/exanding.h minishell.h parser/parser.h syntax_error/syntax_error.h tokenizer/tokenizer.h tree/tree.h utils/minishell_utils.h 
NAME = minishell

all: $(NAME) 

$(NAME): $(OBJS) $(HEADERS) 
	@$(CC) -lreadline $(OBJS) -o $(NAME)
	@echo "compiling the mandatory part"

%.o: %.c 
	@$(CC) $(CFLAGS) -c $< -o $@

re: fclean all

clean:
	@rm -rf $(OBJS) 
	@echo "clean the objects files"

fclean: clean
	@rm -rf $(NAME)
	@echo "clean the executable files"

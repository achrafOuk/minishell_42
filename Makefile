# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: aoukouho <aoukouho@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/05/29 14:44:06 by aoukouho          #+#    #+#              #
#    Updated: 2024/08/01 12:10:09 by aoukouho         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -g -fsanitize=address -Wall -Werror -Wextra  

FILES = builtins/cd.c builtins/echo.c builtins/env.c builtins/exit.c builtins/pwd.c clean_memory/gc.c env_ops/env_ops.c env_ops/export.c env_ops/nodes_manage.c execution/execute_and_signals.c execution/execution.c execution/execution_utils.c execution/execution_utils2.c execution/files_func.c execution/get_io_files.c execution/here_doc.c execution/pipeline.c execution/signals.c expanding/expanding.c expanding/expanding_utils.c expanding/expanding_utils2.c expanding/expanding_utils3.c expanding/remove_quotes.c expanding/wild_cards_exp.c expanding/wild_cards_exp2.c gnl/get_next_line.c main.c parser/nodes_manage.c parser/parser.c syntax_error/syntax_checker.c tokenizer/join.c tokenizer/js_split.c tokenizer/nodes_manage.c tokenizer/tokenize.c tokenizer/tokenizer.c tree/build_tree.c tree/tree.c utils/2d_realloc.c utils/check_double_token.c utils/envcmp.c utils/ft_2dlen.c utils/ft_calloc.c utils/ft_error.c utils/ft_is_space.c utils/ft_isalpha.c utils/ft_isdigit.c utils/ft_itoa.c utils/ft_putstr.c utils/ft_split.c utils/ft_strchr.c utils/ft_strcmp.c utils/ft_strdup.c utils/ft_strjoin.c utils/ft_strlcpy.c utils/ft_strlen.c utils/ft_strncmp.c utils/ft_strstr.c utils/ft_substr.c utils/ft_swap.c utils/get_val_var.c utils/is_between.c utils/is_inside_q.c utils/is_quote.c utils/path_type.c utils/ranger.c utils/setpath.c utils/valid_ident.c
OBJS = $(FILES:.c=.o)

HEADERS = minishell.h
NAME = minishell

READLINE_PATH = $(shell brew --prefix readline)

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME) -L$(READLINE_PATH)/lib -lreadline
	@echo "compiling the mandatory part"

%.o: %.c $(HEADERS)
	@$(CC) $(CFLAGS) -I $(READLINE_PATH)/include -c  $< -o $@ 
re: fclean all

clean:
	@rm -rf $(OBJS) 
	@echo "clean the objects files"

fclean: clean
	@rm -rf $(NAME)
	@echo "clean the executable files"

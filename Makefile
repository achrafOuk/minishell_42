CC = cc

CFLAGS = -Wall -Wextra -Werror -g -fsanitize=address

FILES = builtins/cd.c builtins/echo.c builtins/env.c builtins/exit.c builtins/pwd.c clean_memory/gc.c \
		env_ops/env_ops.c env_ops/export.c env_ops/nodes_manage.c expanding/expading_utils2.c expanding/expanders_utils.c \
		expanding/remove_quotes.c expanding/remove_quotes2.c expanding/remove_spaces.c \
		parser/nodes_manage.c parser/parser.c syntax_error/syntax_checker.c \
		tokenizer/join.c tokenizer/js_split.c tokenizer/nodes_manage.c tokenizer/tokenize.c tokenizer/tokenizer.c \
		tree/build_tree.c tree/build_tree2.c tree/find_operations.c tree/tree.c \
		utils/check_double_token.c utils/envcmp.c utils/ft_2dlen.c utils/ft_strchr.c utils/ft_calloc.c utils/ft_error.c utils/ft_isalpha.c utils/ft_isdigit.c utils/ft_putstr.c utils/ft_strdup.c utils/ft_strjoin.c utils/ft_strlen.c utils/ft_strncmp.c utils/ft_strstr.c utils/ft_substr.c utils/ft_swap.c utils/get_val_var.c utils/is_between.c utils/is_inside_q.c utils/ranger.c utils/valid_ident.c utils/2d_realloc.c \
		gnl/get_next_line.c .visualization.c files_func.c
OBJS = $(FILES:.c=.o)

HEADERS = minishell.h
NAME = minishell

READLINE_PATH = $(shell brew --prefix readline)

all: $(NAME)

$(NAME): $(OBJS) $(HEADERS)
	@$(CC) $(CFLAGS) -I$(READLINE_PATH)/include -L$(READLINE_PATH)/lib -lreadline $(OBJS) main.c here_doc.c signals.c -o $(NAME)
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

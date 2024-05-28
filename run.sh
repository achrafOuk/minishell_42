#cc main.c utils/*.c tokenizer/*.c  clean_memory/*.c tree/*.c syntax_error/*.c parser/*.c builtins/*.c -g -lreadline -fsanitize=address
cc main.c expanding/*.c env_ops/*.c utils/*.c tokenizer/*.c  clean_memory/*.c tree/*.c syntax_error/*.c parser/*.c builtins/*.c -g -lreadline #-fsanitize=address

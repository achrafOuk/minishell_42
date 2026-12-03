*This project has been created as part of the 42 curriculum.*

# minishell

A simplified UNIX command-line interpreter written in C, modeled after **Bash**. Built from scratch using **C**, **POSIX system calls**, and the **GNU Readline** library to handle interactive prompts, lexical parsing, pipes, redirections, environment expansion, signals, and built-in commands.

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Tech Stack](#tech-stack)
- [Architecture](#architecture)
- [Prerequisites](#prerequisites)
- [Installation](#installation)
- [Usage](#usage)
- [Cleanup](#cleanup)
- [Resources](#resources)

## Overview

**Minishell** replicates the core behavior of a UNIX shell. The goal of the project is to build a deep, practical understanding of how command-line interpreters manage processes (`fork`, `execve`, `waitpid`), manipulate file descriptors (`pipe`, `dup2`, `open`, `close`), handle asynchronous signals (`sigaction`, `signal`), and parse user input without memory leaks.

## Features

### Mandatory Features

- **Interactive Prompt & History:** Displays a dynamic prompt and maintains command history via GNU `readline`.
- **Executable Resolution:** Locates and executes binaries using the `PATH` environment variable, or via relative and absolute paths.
- **Quote Handling:**
  - **Single Quotes (`'`):** Prevents interpretation of all metacharacters inside the quoted sequence.
  - **Double Quotes (`"`):** Prevents interpretation of metacharacters except for `$` (dollar sign) expansion.
  - Ignores unclosed quotes and unrequired special characters (`\`, `;`).
- **Redirections:**
  - `<` : Redirects standard input from a file.
  - `>` : Redirects standard output to a file (truncating it).
  - `>>` : Redirects standard output to a file in append mode.
  - `<<` : Here-document (`heredoc`)—reads input until a specified delimiter line is reached without updating history.
- **Pipelines (`|`):** Chains multiple commands together by connecting the `stdout` of each command to the `stdin` of the next.
- **Environment & Exit Status Expansion:**
  - Expands `$VAR` to its corresponding environment value.
  - Expands `$?` to the exit status of the most recently executed foreground pipeline.
- **Signal Handling:** Manages interactive signals using at most one global variable (strictly storing the signal number):
  - `ctrl-C` (`SIGINT`): Displays a new prompt on a new line.
  - `ctrl-D` (`EOF`): Exits the shell cleanly.
  - `ctrl-\` (`SIGQUIT`): Does nothing in interactive mode.
- **Built-in Commands:**
  - `echo` (with `-n` option)
  - `cd` (with relative or absolute path)
  - `pwd` (no options)
  - `export` (no options)
  - `unset` (no options)
  - `env` (no options or arguments)
  - `exit` (no options)

- **Logical Operators & Parentheses:** Supports `&&` (AND) and `||` (OR) conditional execution along with `()` for grouping and operator precedence.
- **Wildcards (`*`):** Expands `*` to match files and directories in the current working directory.

## Tech Stack

- **Language:** C (42 Norm compliant)
- **Build System:** GNU `make` (`cc` with `-Wall -Wextra -Werror`)
- **Libraries:**
  - `libft` (custom C utility library)
  - GNU `readline` (command-line editing and history)
- **System APIs:** POSIX process control, file descriptor management, directory streams (`opendir`/`readdir`), and signal handling.

## Architecture

Minishell processes user input through a multi-stage execution pipeline:

1. **Input & Signal Loop:** Captures input via `readline()` while configuring interactive signal handlers.
2. **Lexer (Tokenizer):** Splits the raw input string into discrete tokens (words, quotes, pipes, redirections, logical operators).
3. **Parser:** Validates syntax (e.g., misplaced pipes/redirections) and structures tokens into an execution tree / command table.
4. **Expander:** Resolves environment variables (`$VAR`), exit status (`$?`), wildcard patterns (`*`), and strips quotes according to Bash quoting rules.
5. **Executor:** Sets up pipes and file descriptor redirections (`dup2`), runs built-in commands in the parent/child process as appropriate, or forks child processes (`fork` + `execve`) to run external binaries.

## Prerequisites

- **Compiler:** `cc` (GCC or Clang)
- **Build Tool:** `make`
- **Dependencies:** GNU `readline` development headers:
  - **Debian/Ubuntu:** `sudo apt-get install libreadline-dev`
  - **macOS (Homebrew):** `brew install readline`

## Installation

Clone the repository and compile the executable using `make`:

```bash
git clone <your-repository-url> minishell
cd minishell
make
```

## Usage

Launch the interactive shell:

```bash
./minishell
```

### Example Commands

```bash
# Pipelines and redirections
minishell$ ls -la | grep ".c" > c_files.txt

# Environment variables and exit status
minishell$ echo "User: $USER | Last exit: $?"

# Here-document
minishell$ cat << EOF
> hello world
> EOF

# Logical operators, parentheses, and wildcards
minishell$ (make && ./minishell) || echo "Build failed"
minishell$ echo *.c
```

## Cleanup

Use the Makefile rules to clean up build artifacts:

```bash
make clean    # Removes object files (.o)
make fclean   # Removes object files and the minishell binary
make re       # Rebuilds the project from scratch
```

## Resources

### Documentation & References

- [GNU Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html) — Official reference for shell grammar, quoting, expansions, and built-in behavior.
- [GNU Readline Library Documentation](https://tiswww.case.edu/php/chet/readline/rltop.html) — Documentation for line editing, prompt redisplay, and history functions.
- **UNIX Manual Pages:** `man 2 fork`, `man 2 execve`, `man 2 pipe`, `man 2 dup2`, `man 2 sigaction`, `man 3 opendir`.

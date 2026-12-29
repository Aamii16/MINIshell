*This project has been created as part of the 42 curriculum by awidadi, amzahir.*

# minishell

## Description

minishell is a small Unix shell written in C, modelled on Bash. It reads a command line, parses it, and runs the result, handling pipes, redirections, environment variables, signals and a set of builtins. The goal of the project is to learn how a shell works internally: parsing, processes, file descriptors and signals.

### Features

- Interactive prompt with command history
- Commands found through `PATH`, or run by relative or absolute path
- Pipelines: `cmd1 | cmd2 | cmd3`
- Redirections: `<`, `>`, `>>`, and heredocs with `<<`
- Single quotes (no expansion) and double quotes (variables are expanded)
- Expansion of environment variables (`$VAR`) and of the last exit status (`$?`)
- Signals: `Ctrl-C` shows a new prompt, `Ctrl-D` exits the shell, `Ctrl-\` does nothing at the prompt

| Builtin | Usage |
|---|---|
| `echo` | `echo [-n] [args...]` |
| `cd` | `cd [path]`, goes to `HOME` without an argument |
| `pwd` | `pwd` |
| `export` | `export [NAME=value...]`, lists variables without an argument |
| `unset` | `unset [NAME...]` |
| `env` | `env` |
| `exit` | `exit [status]` |

The shell does not support `&&`, `||`, `;`, wildcards, `~` or `cd -`.

## Instructions

### Requirements

A C compiler, `make`, and the GNU Readline development files. On Debian or Ubuntu:

```sh
sudo apt install build-essential libreadline-dev
```

### Build and run

```sh
make
./minishell
```

| Target | Effect |
|---|---|
| `make` | Build `minishell` |
| `make clean` | Remove the object files |
| `make fclean` | Remove the object files and the binary |
| `make re` | Rebuild from scratch |

### Example

```
MINISHELL> export NAME=42
MINISHELL> echo "hello $NAME" | tr a-z A-Z
HELLO 42
MINISHELL> echo '$NAME' > out.txt
MINISHELL> cat < out.txt
$NAME
MINISHELL> exit
```

### Checking for leaks

`readline.supp` hides the leaks that come from Readline itself:

```sh
valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes \
    --suppressions=readline.supp ./minishell
```

## How it works

1. **Tokenise**: split the line into words, quoted strings, pipes and redirections.
2. **Expand**: replace variables, remove quotes, and join adjacent pieces into one word.
3. **Check syntax**: reject unclosed quotes and misplaced pipes or redirections.
4. **Build commands**: turn the tokens into a linked list of commands, each with its arguments and redirections, then read any heredocs.
5. **Execute**: run a single builtin in the shell process itself, so that `cd` and `export` take effect. Everything else runs in child processes connected by pipes.

```
includes/       Header files
src/main/       Main loop
src/parsing/    Tokeniser, syntax checks, expansion, quotes, heredocs
src/exec/       Command lookup, pipelines, redirections, signals
src/builtins/   Builtins and environment handling
src/libft/      Utility functions
```

## Authors

| Login | Responsibility |
|---|---|
| awidadi | All command-line parsing |
| amzahir | Builtins and execution |

## Resources

- [Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html)
- [POSIX Shell Command Language](https://pubs.opengroup.org/onlinepubs/9699919799/utilities/V3_chap02.html)
- [GNU Readline documentation](https://tiswww.case.edu/php/chet/readline/rltop.html)
- Manual pages: `fork(2)`, `execve(2)`, `pipe(2)`, `dup2(2)`, `wait(2)`, `signal(2)`

### Use of AI

AI was used as a learning and documentation aid:

- **Explanations**: clarifying the concepts behind the project.
- **Resources**: finding relevant documentation and references.
- **README**: drafting this file with Claude Code, based on the source code.

AI was not used to write the shell's source code.

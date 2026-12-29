CC = cc 
CFLAGS = -I includes -Wall -Wextra -g #-Werror 
SRCS := $(wildcard src/*/*.c)
LIB = -lreadline
BIN = bin
OBJS = $(patsubst %.c, $(BIN)/%.o, $(notdir $(SRCS)))
NAME = minishell
DEP = $(wildcard inludes/*.h)
vpath %.c src/exec src/libft src/parsing src/main src/builtins

all: $(NAME)

$(BIN): 
	mkdir -p $(BIN)

$(BIN)/%.o : %.c $(DEP) | $(BIN)
	$(CC) -c $(CFLAGS)  $<	-o  $@ 

$(NAME): $(OBJS)
	$(CC) $^ $(LIB) -o $(NAME)  

re: fclean all

clean:
	rm -rf $(BIN)

fclean: clean
	rm -rf $(NAME)

.PHONY: 
	all clean fclean re

.SECONDARY: $(OBJS) $(BIN)
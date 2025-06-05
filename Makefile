NAME		= philo
FT_PRINTF	= ft_printf.a
SRCS		= ./src/philo.c ./src/utils.c ./src/routine.c ./src/moves.c \
				./src/time.c ./src/monitor.c ./src/monitor2.c ./src/moves2.c \
				./src/checkers.c
OBJC		= $(patsubst ./src/%.c, $(OBJ_DIR)/%.o, $(SRCS))
OBJ_DIR		= obj
CC			= cc
CFLAGS		= -g3 -Wall -Werror -Wextra
THREAD		= -lpthread
INCLUDE		= -I include
RM			= rm -rf

all: $(NAME)

$(NAME) : $(OBJC)
	@make -C ft_printf
	$(CC) $(CFLAGS) $(OBJC) $(INCLUDE) ft_printf/$(FT_PRINTF) $(THREAD) -o $(NAME)

$(OBJ_DIR)/%.o: ./src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	@make clean -C ft_printf
	${RM} ${OBJC}

fclean: clean
	@make fclean -C ft_printf
	${RM} ${NAME}

re: fclean all

.PHONY: all clean fclean re
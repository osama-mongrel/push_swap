NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
INC = -Iincludes -I$(LIBFT_DIR)

BONUS_DIR = bonus

SRCS = srcs/main.c \
	srcs/stack_utils.c \
	srcs/parse.c \
	srcs/parse_utils.c \
	srcs/moves.c \
	srcs/ops_swap_push.c \
	srcs/ops_rotate.c \
	srcs/ops_rev_rotate.c \
	srcs/helpers.c \
	srcs/helpers_math.c \
	srcs/sort_simple.c \
	srcs/sort_medium.c \
	srcs/sort_complex.c \
	srcs/sort_adaptive.c \
	srcs/bench.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c includes/push_swap.h
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

bonus:
	$(MAKE) -c $(BONUS_DIR)

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -c $(BONUS_DIR) clean
	rm -f $(OBJS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(BONUS_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

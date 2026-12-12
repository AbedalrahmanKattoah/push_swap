
NAME = push_swap
CC = cc
CFLAGS = -Wall -Wextra -Werror

SRC = flags.c chunk_sort.c initialize.c operations.c selection_sort.c stack_utils.c \
	  utils.c main.c push_utils.c validation.c adaptive.c disorder.c bench_utils.c chunk_sort_phase_one.c \
	  chunk_sort_phase_two.c complex.c complex_arr.c complex_cost.c complex_lis.c complex_merge.c complex_rotate.c hardcode.c hardcode_ops.c

OBG = $(SRC:.c=.o)

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a


all: $(NAME)

$(NAME): $(OBG) $(LIBFT)
	$(CC) $(CFLAGS) $(OBG) $(LIBFT) -o $(NAME)


$(LIBFT):
	make -C $(LIBFT_DIR)

clean:
	rm -f $(OBG)
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re

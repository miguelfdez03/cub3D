NAME        = cub3D
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -Iincludes -Ilibft -IMLX42/include -g -Ofast

LIBFT       = libft/libft.a

MLX42       = MLX42/build/libmlx42.a

MLX_FLAGS   = -lglfw -lm -ldl -lpthread

OBJ_DIR     = obj

SRCS =	src/main.c \
		src/executor/raycasting.c \
		src/executor/hook.c \
		src/parser/parser.c \
		src/parser/parser_utils.c \
		src/parser/parser_color.c \
		src/parser/parser_config.c \
		src/parser/parser_map_utils.c \
		src/parser/parser_map_parse.c \
		src/parser/parser_player.c \
		src/parser/validations.c \
		src/parser/validations_chars.c \
		src/parser/validations_borders.c \
		src/parser/validations_closed.c \
		src/executor/auxiliars_raycasting.c \

OBJS        = $(SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(MLX42):
	@cmake MLX42 -B MLX42/build
	@make -C MLX42/build -j4

$(NAME): $(MLX42) $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLX42) $(LIBFT) $(MLX_FLAGS) -o $(NAME)

$(LIBFT):
	@make -C libft

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@make clean -C libft
	@rm -rf $(OBJ_DIR)
	@rm -rf MLX42/build

fclean: clean
	@make fclean -C libft
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
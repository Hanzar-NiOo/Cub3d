NAME = cub3D

CC = cc
CFLAGS = -Wall -Wextra -Werror

OS := $(shell uname -s)

ifeq ($(OS), Darwin)
    MLX_DIR = mlx
    MLX_FLAGS = -L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit
else
    MLX_DIR = mlx
    MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
endif

LIBMLX = $(MLX_DIR)/libmlx.a
HEADERS = -Iinc -I$(MLX_DIR) -Ilibft -Ignl3
LIBS = $(MLX_FLAGS)
LIBFT = libft/libft.a

SRC_DIR = src
OBJ_DIR = obj

SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/parser/parser.c \
       $(SRC_DIR)/parser/parser_identifiers.c \
       $(SRC_DIR)/parser/map_utils.c \
       $(SRC_DIR)/engine/init_mlx.c \
       $(SRC_DIR)/engine/init_engine.c \
       $(SRC_DIR)/engine/raycaster.c \
       $(SRC_DIR)/engine/ray_projection.c \
       $(SRC_DIR)/engine/renderer.c \
       $(SRC_DIR)/engine/render_utils.c \
       $(SRC_DIR)/engine/minimap_renderer.c \
       $(SRC_DIR)/engine/minimap_entities.c \
       $(SRC_DIR)/engine/hud_renderer.c \
       $(SRC_DIR)/engine/hud_weapons.c \
       $(SRC_DIR)/engine/spawner.c \
       $(SRC_DIR)/engine/textures.c \
       $(SRC_DIR)/engine/texture_loader.c \
       $(SRC_DIR)/engine/sprite_caster.c \
       $(SRC_DIR)/engine/sprite_renderer.c \
       $(SRC_DIR)/engine/sprite_combat.c \
       $(SRC_DIR)/engine/sprite_interactions.c \
       $(SRC_DIR)/hooks/key_hooks.c \
       $(SRC_DIR)/hooks/mouse_hooks.c \
       $(SRC_DIR)/hooks/movement.c \
       $(SRC_DIR)/hooks/combat_hooks.c \
       gnl3/get_next_line.c \
       gnl3/get_next_line_utils.c

OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(LIBMLX) $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	@$(CC) $(OBJS) $(LIBFT) $(LIBS) $(HEADERS) -o $(NAME)
	@echo "\033[32mBuild Complete: $(NAME) for $(OS)\033[0m"

$(LIBFT):
	@make bonus -C libft

$(LIBMLX):
	@echo "\033[33mBuilding MiniLibX for $(OS)...\033[0m"
	@make -C $(MLX_DIR) > /dev/null 2>&1

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(HEADERS) -c $< -o $@

clean:
	@rm -rf $(OBJ_DIR)
	@make -C libft clean
	@make -C $(MLX_DIR) clean > /dev/null 2>&1

fclean: clean
	@rm -f $(NAME)
	@make -C libft fclean

re: fclean all

.PHONY: all clean fclean re mlx libft

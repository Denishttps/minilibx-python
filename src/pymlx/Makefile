# ─── Paths ────────────────────────────────────────────────────────────────────
# Set MLX_DIR to wherever mlx_linux lives (clone it next to this folder
# or pass it on the command line: make MLX_DIR=../../mlx_linux)
MLX_DIR  ?= ./lib/minilibx-linux

# ─── Compiler ─────────────────────────────────────────────────────────────────
CC       = gcc
CFLAGS   = -Wall -Wextra -Werror -O2 -fPIC
INCLUDES = -I$(MLX_DIR) -I.

# ─── Sources ──────────────────────────────────────────────────────────────────
SRC      = mlx_wrapper.c
OBJ      = $(SRC:.c=.o)
TARGET   = lib/libmlx_wrapper.so

# ─── MiniLibX library ─────────────────────────────────────────────────────────
MLX_LIB  = $(MLX_DIR)/libmlx_Linux.a
MLX_DEPS = -L$(MLX_DIR) -lmlx_Linux -lXext -lX11 -lm -lz

# ─── Rules ────────────────────────────────────────────────────────────────────
all: $(MLX_LIB) $(TARGET)

# Build MiniLibX itself if it hasn't been built yet
$(MLX_LIB):
	$(MAKE) -C $(MLX_DIR)

%.o: %.c mlx_wrapper.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(TARGET): $(OBJ) $(MLX_LIB)
	$(CC) -shared -o $@ $(OBJ) $(MLX_DEPS)
	@echo "✓  $(TARGET) built"

# ─── Utility ──────────────────────────────────────────────────────────────────
clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(TARGET)

re: fclean all

.PHONY: all clean fclean re

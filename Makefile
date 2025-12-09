# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/07 23:15:04 by xlebecq           #+#    #+#              #
#    Updated: 2025/12/09 16:35:19 by maiboyer         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #
NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD -MP -g3 -O2
RM = rm -f

HEADER_DIR = includes/
LIBFT_DIR  = libft/
SRCS_DIR   = srcs/
OBJS_DIR   = .objs/
MLX_DIR    = mlx/
BLX_DIR    = blx/

LIBFT = $(shell realpath -m $(LIBFT_DIR)/libft.a)
MLX =   $(shell realpath -m $(MLX_DIR)/libmlx.a )
BLX =   $(shell realpath -m $(BLX_DIR)/libblx.a )

LDLIBS = -L$(LIBFT_DIR) -L$(BLX_DIR) -L$(MLX_DIR) -lblx -lmlx -lX11 -lXext -lm -lft

CFLAGS += -I$(HEADER_DIR) -I$(LIBFT_DIR) -I$(BLX_DIR)/include -I$(MLX_DIR)
CFLAGS += -g3

SRC_FILES =                      \
       loop.c                    \
       main.c                    \
       ray.c                     \
       draw_2d/draw2d.c          \
       movement/collision.c      \
       movement/input.c          \
       parsing/color.c           \
       parsing/flood_fill.c      \
       parsing/free_map.c        \
       parsing/gnl/gnl.c         \
       parsing/gnl/gnl2.c        \
       parsing/load_textures.c   \
       parsing/map_part.c        \
       parsing/map_utils.c       \
       parsing/metadata.c        \
       parsing/parsing.c         \
       parsing/str_has_prefix.c  \
       parsing/tab.c             \
       parsing/utils.c           \
       

SRCS = $(addprefix $(SRCS_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJS_DIR), $(SRC_FILES:.c=.o))

all: $(NAME)

$(MLX_DIR):
	git clone git@github.com:42paris/minilibx-linux.git $(MLX_DIR)

$(MLX):
	@if [ ! -d "$(MLX_DIR)" ]; then \
		git clone git@github.com:42paris/minilibx-linux.git $(MLX_DIR);\
	fi
	@$(MAKE) --no-print-directory -C $(MLX_DIR) -f Makefile.mk libmlx.a INC=/var/empty

$(BLX):
	@$(MAKE) --no-print-directory -C $(BLX_DIR)                libblx.a
	
$(LIBFT):
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR)              libft.a

$(NAME): $(MLX) $(BLX)  $(LIBFT) $(OBJS)
	@echo " CCLD $@"
	@$(CC) $(CFLAGS) $(OBJS) $(LDLIBS) -o $(NAME)

$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	@mkdir -p $(dir $@)
	@echo " CC $@"
	@$(CC) $(CFLAGS) -c $< -o $@


clean:
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR)              fclean 
	@-$(MAKE) --no-print-directory -C $(MLX_DIR) -f Makefile.mk clean  
	@$(MAKE) --no-print-directory -C $(BLX_DIR)                fclean 
	@echo " RM $(OBJS_DIR)"
	@$(RM) -r $(OBJS_DIR)

fclean: clean
	@echo " RM $(NAME)"
	@$(RM) $(NAME)

re: fclean all

-include $(OBJS:.o=.d) $(BLX:.a=.d) $(LIBFT:.a=.d)

.PHONY: all clean fclean re

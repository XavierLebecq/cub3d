# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/07 23:15:04 by xlebecq           #+#    #+#              #
#    Updated: 2025/06/23 18:30:30 by maiboyer         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD -MP
RM = rm -f

HEADER_DIR = includes/
LIBFT_DIR = libft/
SRCS_DIR = srcs/
OBJS_DIR = .objs/
MLX_DIR = ./minilibx-linux
BLX_DIR = ./blx

LIBFT = $(LIBFT_DIR)/libft.a
MLX = $(MLX_DIR)/libmlx.a
BLX = $(BLX_DIR)/libblx.a

LDLIBS = -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx -L$(BLX_DIR) -lblx

CFLAGS += -I$(HEADER_DIR) -I$(LIBFT_DIR) -I$(BLX_DIR)/include -I./minilibx-linux

SRC_FILES = \
       main.c

SRCS = $(addprefix $(SRCS_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJS_DIR), $(SRC_FILES:.c=.o))

export MLX_DIR
export BLX_DIR

all: $(LIBFT) $(MLX) $(BLX) $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

$(BLX):
	$(MAKE) -C $(BLX_DIR)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDLIBS) -o $(NAME)

$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) fclean -C $(LIBFT_DIR)
	$(MAKE) clean -C $(MLX_DIR)
	$(MAKE) clean -C $(BLX_DIR)
	$(RM) -r $(OBJS_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

-include $(OBJS:.o=.d)

.PHONY: all clean fclean re

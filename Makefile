# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/07 23:15:04 by xlebecq           #+#    #+#              #
#    Updated: 2025/06/16 23:09:19 by xlebecq          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD -MP -Wunused-function -g3
RM = rm -f

HEADER_DIR = includes/
LIBFT_DIR = libft/
SRCS_DIR = srcs/
OBJS_DIR = .objs/
MLX_DIR = minilibx-linux

LIBFT = $(LIBFT_DIR)/libft.a
MLX = $(MLX_DIR)/libmlx.a

LDLIBS = -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx

CFLAGS += -I$(HEADER_DIR) -I$(LIBFT_DIR) -I./minilibx-linux

SRC_FILES = \
       main.c

SRCS = $(addprefix $(SRCS_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJS_DIR), $(SRC_FILES:.c=.o))

all: $(LIBFT) $(MLX) $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(MLX):
	$(MAKE) -C $(MLX_DIR)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDLIBS) -o $(NAME)

$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) fclean -C $(LIBFT_DIR)
	$(MAKE) clean -C $(MLX_DIR)
	$(RM) -r $(OBJS_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

-include $(OBJS:.o=.d)

.PHONY: all clean fclean re

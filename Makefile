# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/07 23:15:04 by xlebecq           #+#    #+#              #
#    Updated: 2025/06/23 22:32:05 by maiboyer         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD -MP
RM = rm -f

HEADER_DIR = includes/
LIBFT_DIR  = libft/
SRCS_DIR   = srcs/
OBJS_DIR   = .objs/
MLX_DIR    = ./minilibx-linux
BLX_DIR    = ./blx

LIBFT = $(LIBFT_DIR)/libft.a
MLX = $(MLX_DIR)/libmlx.a
BLX = $(BLX_DIR)/libblx.a

LDLIBS = -L$(LIBFT_DIR) -lft -L$(BLX_DIR) -lblx -L$(MLX_DIR) -lmlx -lX11 -lXext -lm

CFLAGS += -I$(HEADER_DIR) -I$(LIBFT_DIR) -I$(BLX_DIR)/include -I./minilibx-linux

SRC_FILES = \
       main.c

SRCS = $(addprefix $(SRCS_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJS_DIR), $(SRC_FILES:.c=.o))

all: $(NAME)

$(MLX_DIR):
	git clone git@github.com:42paris/minilibx-linux.git $(MLX_DIR)

$(NAME): $(OBJS) $(MLX_DIR)
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR)              libft.a
	@$(MAKE) --no-print-directory -C $(MLX_DIR) -f Makefile.mk libmlx.a INC=/var/empty
	@$(MAKE) --no-print-directory -C $(BLX_DIR)                libblx.a
	$(CC) $(CFLAGS) $(OBJS) $(LDLIBS) -o $(NAME)

$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR)              fclean 
	@$(MAKE) --no-print-directory -C $(MLX_DIR) -f Makefile.mk clean  
	@$(MAKE) --no-print-directory -C $(BLX_DIR)                fclean 
	$(RM) -r $(OBJS_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

-include $(OBJS:.o=.d)

.PHONY: all clean fclean re

# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <marvin@42.fr>                     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/06 14:59:16 by xlebecq           #+#    #+#              #
#    Updated: 2025/06/06 16:33:30 by xlebecq          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3d
CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD -MP -Wunused-function -g3
RM = rm -f

HEADER_DIR = ./includes/
LIBFT_DIR = ./libft/
SRCS_DIR = ./srcs/
OBJS_DIR = .objs/

LIBS = -lmlx
LIBFT = $(LIBFT_DIR)/libft.a

CFLAGS += -I$(HEADER_DIR) -I$(LIBFT_DIR)

BLUE = \033[34m
GREEN = \033[32m
RESET = \033[0m

SRCS = \
       main.c

all: $(LIBFT) $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(OBJS)
	$(CC) $(CLAGS) $(OBJS) -L$(LIBFT_DIR) -lft $(LIBS) -o $(NAME)
	@echo "$(BLUE)[LINK]$(RESET) $(GREEN)$(NAME) successfully built.$(RESET)"

$(OBJS_DIR)%.o $(SRCS_DIR)$.c
	mkdir -p $(dir $@)
	$(CC) $(CLFAGS) -c $< -o $@
	@echo "$(BLUE)[CC]$(RESET) compiling $<"


clean:
	$(MAKE) clean -C $(LIBFT_DIR)
	$(RM) -r $(OBJS_DIR)
	@echo "$(GREEN)Cleaned object files. $(RESET)"

fclean: clean
	$(RM) $(NAME)
	@echo "$(GREEN)Fully cleaned $(NAME).$(RESET)"

re: fclean all

run: all
	@echo "$(GREEN)Starting $(NAME)...$(RESET)"
	./$(NAME)




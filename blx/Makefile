# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/23 17:00:51 by maiboyer          #+#    #+#              #
#    Updated: 2025/06/23 19:31:02 by maiboyer         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

INCLUDE_DIR =./include
SRC_DIR     =./src
BUILD_DIR  ?= ./build
MLX_DIR    ?= ../minilibx-linux

SRCS_FILES=                                                                    \
blx.c                                                                          \
blx_create_fontsheet.c                                                         \
blx_handlers.c                                                                 \
blx_keycode.c                                                                  \
draw/draw.c                                                                    \
draw/draw_circle.c                                                             \
draw/draw_line.c                                                               \
draw/draw_rect.c                                                               \
draw/draw_sprite.c                                                             \
draw/draw_string.c                                                             \
inputs.c                                                                       \
logic.c                                                                        \
mouse.c                                                                        \
sprite/draw_image.c                                                            \
sprite/draw_pixel_onto.c                                                       \
sprite/draw_string.c                                                           \
sprite/free_image.c                                                            \
sprite/get_pixel.c                                                             \
sprite/new_image.c                                                             \
sprite/sprite_draw_onto_sprite.c

NAME=libblx.a

INCLUDE  = -I$(INCLUDE_DIR) -I$(MLX_DIR)
CC       = cc
CFLAGS   = -Wall -Wextra -Werror -MMD -MP
CFLAGS += '-DERROR=((void)printf("ERROR HERE: " __FILE__ ":%d in %s\n", __LINE__, __func__), 1)'

OBJS = $(addprefix $(BUILD_DIR)/,$(SRCS_FILES:.c=.o))
DEPS = $(addprefix $(BUILD_DIR)/,$(SRCS_FILES:.c=.d))
SRCS = $(addprefix $(SRC_DIR)/,$(SRCS_FILES:.c=.o))


all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

re: fclean all

fclean: clean
	rm -rf $(NAME)
clean: 
	rm -rf $(BUILD_DIR)

-include $(DEPS)

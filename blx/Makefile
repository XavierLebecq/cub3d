# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/06/23 17:00:51 by maiboyer          #+#    #+#              #
#    Updated: 2025/06/24 00:30:23 by maiboyer         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

INCLUDE_DIR =./include
SRC_DIR     =./src
BUILD_DIR  ?= ./build
MLX_DIR    ?= ../mlx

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

OBJS = $(addprefix $(BUILD_DIR)/,$(SRCS_FILES:.c=.o))
DEPS = $(addprefix $(BUILD_DIR)/,$(SRCS_FILES:.c=.d))
SRCS = $(addprefix $(SRC_DIR)/,$(SRCS_FILES))


all: $(NAME)

$(NAME): $(OBJS) $(NAME:.a=.d)
	@echo " AR $(NAME)"
	@ar rcs $(NAME) $(OBJS)

# here is what this does: collect all the .d files contents: cat $(DEPS)
# format them so every `file` is onto a single line: the big sed
# makes every filepath absolute (start with an /): xargs realpath
# sort and remove duplicate: sort -u
# make them pretty in the .d file: xargs printf
#
# now we have a libft.d that tells us that every .c/.h that will trigger a
# rebuild for the libft.a
$(NAME:.a=.d): $(OBJ)
	@echo "$(shell realpath $(NAME)): \\" > $@
	@cat $(DEPS) | sed -e 's/^[^:]*: */  /;s/  / /g;s/ /\n/g;/^$$/d'| \
	 xargs realpath | sort -u | xargs printf '%-78s\\\n' >> $@


$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo " CC $@"
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

re: fclean all

fclean: clean
	@echo " RM $(NAME) $(NAME:.a=.d)"
	@rm -rf $(NAME) $(NAME:.a=.d)

clean: 
	@echo " RM $(BUILD_DIR)"
	@rm -rf $(BUILD_DIR)

-include $(DEPS)

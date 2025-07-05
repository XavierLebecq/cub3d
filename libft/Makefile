# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/11/15 18:00:37 by xlebecq           #+#    #+#              #
#    Updated: 2025/07/05 17:34:38 by maiboyer         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

INCLUDE_DIR = .
SRC_DIR     = ./src
BUILD_DIR  ?= ./build

SRCS_FILES=                                                                    \
		ft_atoi.c \
		ft_bzero.c \
		ft_calloc.c \
		ft_isalnum.c \
		ft_isalpha.c \
		ft_isascii.c \
		ft_isdigit.c \
		ft_isprint.c \
		ft_isspace.c \
		ft_itoa.c \
		ft_memchr.c \
		ft_memcmp.c \
		ft_memcpy.c \
		ft_memmove.c \
		ft_memset.c \
		ft_putchar_fd.c \
		ft_putendl_fd.c \
		ft_putnbr_fd.c \
		ft_putstr_fd.c \
		ft_split.c \
		ft_strchr.c \
		ft_strdup.c \
		ft_striteri.c \
		ft_strjoin.c \
		ft_strlcat.c \
		ft_strlcpy.c \
		ft_strlen.c \
		ft_strmapi.c \
		ft_strncmp.c \
		ft_strnstr.c \
		ft_strrchr.c \
		ft_strtrim.c \
		ft_substr.c \
		ft_tolower.c \
		ft_toupper.c

NAME=libft.a

INCLUDE  = -I$(INCLUDE_DIR)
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

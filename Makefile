# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/16 21:47:49 by acharvoz          #+#    #+#              #
#    Updated: 2025/10/13 18:22:06 by acharvoz         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRCS =			main.c								\
				utils.c								\
				utils2.c							\
				utils3.c							\
				mlx_hooks.c							\
				window_screen.c						\
				parsing/cub_file.c					\
				parsing/cub_file_utils.c			\
				parsing/cub_file_utils2.c			\
				parsing/parsing_map.c				\
				parsing/parsing_map_utils.c			\
				minimap/minimap.c					\
				minimap/minimap_utils.c				\
				game_loop.c							\
				get_next_line/get_next_line.c		\
				get_next_line/get_next_line_utils.c	\
				raycasting.c						\
				raycasting_utils.c					\
				walls.c								\
				walls_utils.c						\

NAME = cub3D
CC = cc
CFLAGS = -Wall -Werror -Wextra #-fsanitize=address -g3
RM = rm -f

LIBFT_DIR = ../libft/
LIBFT = $(LIBFT_DIR)/libft.a
MLX = -L./minilibx-linux -lmlx -lX11 -lXext -lm

OBJS = $(SRCS:.c=.o)
INCLUDES = -I$(LIBFT_DIR) -I./minilibx-linux -I./includes

.c.o:
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $(<:.c=.o)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME) $(MLX)

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

all: $(NAME)

clean:
	$(RM) $(OBJS)
	@$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
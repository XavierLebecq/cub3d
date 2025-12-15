/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 14:34:15 by xlebecq           #+#    #+#             */
/*   Updated: 2025/12/15 14:16:12 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_sprite.h"
#include "cub3d.h"
#include "fcntl.h"
#include "get_next_line.h"
#include "libft.h"
#include <stdlib.h>

bool	game_loop(t_blx *ctx);

void	free_func(t_blx_app data)
{
	t_game	*game;

	game = data.data;
	free_map(game->map);
	blx_sprite_free(game->tex_no);
	blx_sprite_free(game->tex_so);
	blx_sprite_free(game->tex_ea);
	blx_sprite_free(game->tex_we);
}

char	**get_all_lines(const char *file);

int	main(int argc, char **argv)
{
	t_blx		app;
	t_blx_app	data;
	t_game		game;

	(void)malloc(3);
	(void)(argc--, argv++);
	(void)(argc);
	ft_bzero(&game, sizeof(game));
	game.fov = 45;
	game.mouse_enable = false;
	game.map = parse_map(argv[0]);
	if (!game.map)
		return (printf("Failed to parse map '%s'\n", argv[0]), 1);
	data.data = &game;
	data.pixel_size = 1;
	data.size_x = 1200;
	data.size_y = 800;
	data.title = "hello :)";
	if (blx_initialize(game_loop, free_func, data, &app))
		return (free_map(game.map), 1);
	if (!load_textures(&app, &game))
		app._data.exit = true;
	blx_run(app);
}

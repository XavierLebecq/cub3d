/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 14:34:15 by xlebecq           #+#    #+#             */
/*   Updated: 2025/12/04 14:26:04 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_sprite.h"
#include "cub3d.h"
#include "fcntl.h"
#include "get_next_line.h"
#include "libft.h"

bool	game_loop(t_blx *ctx);
void	free_func(t_blx_app data)
{
	free_map(((t_game *)data.data)->map);
}

char	**get_all_lines(const char *file);

int	main(int argc, char **argv)
{
	t_blx		app;
	t_blx_app	data;
	t_game		game;

	(void)(argc--, argv++);
	(void)(argc);
	ft_bzero(&game, sizeof(game));
	game.fov = 60;
	game.mouse_enable = false;
	game.map = parse_map(argv[0]);
	if (!game.map)
		return (printf("Failed to parse map '%s'\n", argv[0]), 1);
	printf("C %d,%d,%d\n", game.map->col_ceil.r, game.map->col_ceil.g,
		game.map->col_ceil.b);
	printf("F %d,%d,%d\n", game.map->col_floor.r, game.map->col_floor.g,
		game.map->col_floor.b);
	printf("NO '%s'\n", game.map->tex_no);
	printf("SO '%s'\n", game.map->tex_so);
	printf("WE '%s'\n", game.map->tex_we);
	printf("EA '%s'\n", game.map->tex_ea);
	printf("\n");
	for (int i = 0; game.map->data[i]; i++)
	{
		printf("'%s'\n", game.map->data[i]);
	}
	printf("\n");
	printf("POS => (%f, %f)\n", game.map->pos.x, game.map->pos.y);
	printf("ANG => %f\n", game.map->angle);
	data.data = &game;
	data.pixel_size = 1;
	data.size_x = 1200;
	data.size_y = 800;
	data.title = "hello :)";
	if (blx_initialize(game_loop, free_func, data, &app))
		return (ERROR);
	if (blx_sprite_from_xpm(&app, "./north.xpm", &game.tex_no))
		return (printf("FAILED TO OPEN TEXTURE WTF ?????"), 1);
	if (blx_sprite_from_xpm(&app, "./north.xpm", &game.tex_so))
		return (printf("FAILED TO OPEN TEXTURE WTF ?????"), 1);
	if (blx_sprite_from_xpm(&app, "./north.xpm", &game.tex_ea))
		return (printf("FAILED TO OPEN TEXTURE WTF ?????"), 1);
	if (blx_sprite_from_xpm(&app, "./north.xpm", &game.tex_we))
		return (printf("FAILED TO OPEN TEXTURE WTF ?????"), 1);
	blx_run(app);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw2d.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:51:22 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/23 18:18:47 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "blx.h"
#include <math.h>

void	draw_player(t_blx *ctx, t_game *game)
{
	t_vi2d	endline;

	endline = \
	vi2d(((game->map->pos.x + (cos(game->map->angle)) * \
		(double)PLAYERSIZE) * (double)CELLSIZE), ((game->map->pos.y + \
		(sin(game->map->angle)) * (double)PLAYERSIZE) * (double)CELLSIZE));
	blx_draw_line(ctx, vi2d((game->map->pos.x) * \
		(double)CELLSIZE, (game->map->pos.y) * (double)CELLSIZE), endline, \
		new_color(0, 255, 0));
	blx_draw_circle(ctx, vi2d(game->map->pos.x * CELLSIZE, game->map->pos.y \
		* CELLSIZE), (PLAYERSIZE * CELLSIZE) - 1, new_color(255, 0, 0));
	blx_draw(ctx, endline, new_color(0, 0, 255));
}

void	get_colors(char tile, t_color *fill, t_color *border)
{
	if (tile == 0)
	{
		*fill = new_color(255, 0, 0);
		*border = new_color(0, 0, 0);
	}
	else if (tile == '0')
	{
		*fill = new_color(0x1E, 0x1E, 0x1E);
		*border = new_color(0xE1, 0xE1, 0xE1);
	}
	else if (tile == '1')
	{
		*fill = new_color(127, 127, 127);
		*border = new_color(0xE1, 0xE1, 0xE1);
	}
	else
	{
		*fill = new_color(0, 0, 255);
		*border = new_color(0, 0, 255);
	}
}

void	draw_map(t_blx *ctx, t_game *game)
{
	t_vi2d	t;
	t_color	fill;
	t_color	borders;

	t = vi2d(0, 0);
	while (t.y < game->map->h)
	{
		t.x = 0;
		while (t.x < game->map->w)
		{
			get_colors(get_tile_at(game->map, t.x, t.y), &fill, &borders);
			blx_fill_rect(ctx, vi2d(t.x * CELLSIZE, t.y * \
				CELLSIZE), vi2d((t.x + 1) * CELLSIZE - 1, \
				(t.y + 1) * CELLSIZE - 1), fill);
			blx_draw_rect(ctx, vi2d(t.x * CELLSIZE, t.y * \
				CELLSIZE), vi2d((t.x + 1) * CELLSIZE - 1, \
				(t.y + 1) * CELLSIZE - 1), borders);
			t.x++;
		}
		t.y++;
	}
}

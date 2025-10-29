/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:54:23 by maiboyer          #+#    #+#             */
/*   Updated: 2025/10/29 17:46:07 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "blx.h"
#include <math.h>

bool	handle_input(t_blx *ctx, t_game *game);
void	draw_map(t_blx *ctx, t_game *game);
void	draw_player(t_blx *ctx, t_game *game);

bool    hit_wall(t_game *game, double pos_x, double pos_y, double angle, double t)
{
    double X = pos_x + cos(angle) * t;
    double Y = pos_y + sin(angle) * t;
    return (get_tile_at(game->map, X, Y) == '1');
}

void    draw_ray(t_blx *ctx, t_game *game)
{
    double angle = game->map->angle;
    double pos_x = game->map->pos.x;
    double pos_y = game->map->pos.y;
    double t = 0.01;
    while(!hit_wall(game, pos_x, pos_y, angle, t))
        t += 0.01;
    double X = pos_x + cos(angle) * t;
    double Y = pos_y + sin(angle) * t;
    blx_draw_line(ctx, vi2d(pos_x * CELLSIZE, pos_y * CELLSIZE),vi2d(X * CELLSIZE, Y * CELLSIZE), new_color(255, 0, 0));
}

bool	game_loop(t_blx *ctx)
{
	t_game	*game;

	game = ctx->app.data;
	if (handle_input(ctx, game))
		return (true);
	blx_clear(ctx, new_color(0x1E, 0x1E, 0x1E));
	draw_map(ctx, game);
	draw_player(ctx, game);
    draw_ray(ctx, game);
	return (false);
}

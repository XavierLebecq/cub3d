/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:54:23 by maiboyer          #+#    #+#             */
/*   Updated: 2025/12/04 07:34:17 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "blx.h"
#include <math.h>

#define COL_CEILING new_color(100, 100, 255)
#define COL_WALL    new_color(200, 200, 200)
#define COL_FLOOR   new_color(80, 80, 80)

bool	handle_input(t_blx *ctx, t_game *game);
bool    hit_wall(t_game *game, double pos_x, double pos_y,
                 double angle, double t)
{
    double  x;
    double  y;
    int     mx;
    int     my;

    x = pos_x + cos(angle) * t;
    y = pos_y + sin(angle) * t;
    mx = (int)x;
    my = (int)y;
    if (mx < 0 || my < 0
        || mx >= game->map->w
        || my >= game->map->h)
        return (true);
    return (get_tile_at(game->map, mx, my) == '1');
}

double  cast_single_ray(t_game *game, double angle)
{
    double  pos_x;
    double  pos_y;
    double  t;

    pos_x = game->map->pos.x;
    pos_y = game->map->pos.y;
    t = 0.01;
    while (!hit_wall(game, pos_x, pos_y, angle, t) && t < 50.0)
        t += 0.01;
    return (t);
}

void    draw_wall(t_blx *ctx, int x, double wall_height)
{
    double  horizon;
    int     wall_start;
    int     wall_end;
    int     y;
    t_color draw_color;

    horizon = (double)ctx->app.size_y / 2.0;
    wall_start = (int)(horizon - wall_height / 2.0);
    wall_end = (int)(horizon + wall_height / 2.0);
    if (wall_start < 0)
        wall_start = 0;
    if (wall_end >= (int)ctx->app.size_y)
        wall_end = ctx->app.size_y - 1;
    y = 0;
    while (y < (int)ctx->app.size_y)
    {
        if (y < wall_start)
            draw_color = COL_CEILING;
        else if (y <= wall_end)
            draw_color = COL_WALL;
        else
            draw_color = COL_FLOOR;
        blx_draw(ctx, vi2d(x, y), draw_color);
        y++;
    }
}

void    cast_all_rays(t_blx *ctx, t_game *game)
{
    int     i;
    double  fov_rad;
    double  ray_angle;
    double  dist;
    double  wall_height;
    double  proj_plane;

    fov_rad = game->fov * (PI / 180.0);
    proj_plane = ((double)ctx->app.size_x / 2.0) / tan(fov_rad / 2.0);
    i = 0;
    while (i < (int)ctx->app.size_x)
    {
        ray_angle = game->map->angle
            - (fov_rad / 2.0)
            + ((double)i / (double)ctx->app.size_x) * fov_rad;
        dist = cast_single_ray(game, ray_angle);
        dist = dist * cos(ray_angle - game->map->angle);
        if (dist < 0.0001)
            dist = 0.0001;
        wall_height = proj_plane / dist;
        draw_wall(ctx, i, wall_height);
        i++;
    }
}

bool    game_loop(t_blx *ctx)
{
    t_game  *game;
    game = ctx->app.data;
    if (handle_input(ctx, game))
        return (true);
    blx_clear(ctx, new_color(0x00, 0x00, 0x00));
    cast_all_rays(ctx, game);
	return (false);
}

/* MINIMAP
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
}*/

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

#include "blx_colors.h"
#include "blx_vec2.h"
#include "cub3d.h"
#include "blx.h"
#include <math.h>

bool	handle_input(t_blx *ctx, t_game *game);
void	draw_map(t_blx *ctx, t_game *game);
void	draw_player(t_blx *ctx, t_game *game);
char get_wall_side(t_vf2d hit, t_vi2d cell)
{
    const t_vf2d celld = vf2d((double)cell.x + 0.5, (double)cell.y + 0.5);

    const double angle = atan2(hit.x - celld.x, hit.y - celld.y);

    if (angle > -(PI / 4.f) && angle < (PI / 4))
        return ('E');
    if (angle > (PI / 4.f) && angle < ((3 * PI) / 4))
        return ('N');
    if (angle > -((3 * PI) / 4) && angle < -(PI / 4.f))
        return ('S');
    else 
        return ('W');
    
}
#define STEP 0.005f

bool    hit_wall(t_game *game, double pos_x, double pos_y, double angle, double t)
{
    double X = pos_x + cos(angle) * t;
    double Y = pos_y + sin(angle) * t;
    return (
        get_tile_at(game->map, X, Y) == '1' //|| 
        // get_tile_at(game->map, X + STEP, Y) == '1' || 
        // get_tile_at(game->map, X - STEP, Y) == '1' || 
        // get_tile_at(game->map, X, Y + STEP) == '1' || 
        // get_tile_at(game->map, X, Y - STEP) == '1' || 
        // get_tile_at(game->map, X + STEP, Y + STEP) == '1' || 
        // get_tile_at(game->map, X - STEP, Y + STEP) == '1' || 
        // get_tile_at(game->map, X + STEP, Y + STEP) == '1' || 
        // get_tile_at(game->map, X + STEP, Y - STEP) == '1'
    );
}

#define RAY_STEP 0.005

double    draw_ray(t_blx *ctx, t_game *game, double angle, char *side)
{
    double pos_x = game->map->pos.x;
    double pos_y = game->map->pos.y;
    double t = 0;
    while(!hit_wall(game, pos_x, pos_y, angle, t))
        t += RAY_STEP;
    double X = pos_x + cos(angle) * t;
    double Y = pos_y + sin(angle) * t;
    (void)(X + Y);
    (void)(ctx);
   // blx_draw_line(ctx, vi2d(pos_x * CELLSIZE, pos_y * CELLSIZE),vi2d(X * CELLSIZE, Y * CELLSIZE), new_color(255, 0, 0));
    if (side)
        *side = get_wall_side(vf2d(X, Y), vi2d(X, Y));
    t *= cos(game->map->angle - angle);
    return t; // distance par rapport au mur
}

double deg_to_rad(double r)
{
    return (r / 360) * (PI  * 2);
}
double rad_to_deg(double d)
{
    return (d * 360) / (PI  * 2);
}

unsigned int abs_sub(unsigned int lhs, unsigned int rhs)
{
    if (lhs > rhs)
        return (lhs - rhs);
    else 
        return (rhs - lhs);
}

void draw_wall(t_blx *ctx, t_game *game, int i, double dist, char wall_side)
{
    (void)(game);
    const unsigned int mid = ctx->app.size_y / 2;
    unsigned int height = 0;
    if (dist >= 0.001)
        height = ctx->app.size_y / (dist * 3.);
    t_color col = new_color(0, 0, 0);
    if (wall_side == 'N')
        col = new_color(0, 255, 0);
    if (wall_side == 'S')
        col = new_color(255, 0, 0);
    if (wall_side == 'W')
        col = new_color(0, 0, 255);
    if (wall_side == 'E')
        col = new_color(255, 255, 255);

    for (unsigned int y = 0; y < ctx->app.size_y; y++)
    {
        if (abs_sub(mid, y) < height)
            blx_draw(ctx, vi2d(i, y), col);
        else if (y < mid)
            blx_draw(ctx, vi2d(i, y), game->map->col_ceil);
        else
            blx_draw(ctx, vi2d(i, y), game->map->col_floor);
    }
}



bool	game_loop(t_blx *ctx)
{
	t_game	*game;

	game = ctx->app.data;
	if (handle_input(ctx, game))
		return (true);
	blx_clear(ctx, new_color(0x1E, 0x1E, 0x1E));
	//draw_map(ctx, game);
	//draw_player(ctx, game);
    double i = 0;
    const double max_ray = ctx->app.size_x;
    const double fov = 60;

    while (i < max_ray)
    {
        char side;
        side = 0;
        double dist = draw_ray(ctx, game, deg_to_rad(
            (rad_to_deg(game->map->angle) - fov / 2.0) + (i / max_ray) * fov),
            &side
        );
        (void)(dist);
        //printf("Wall at dist %f\n", dist);
        draw_wall(ctx, game, i, dist, side);
        i += 1;
    }
	return (false);
}

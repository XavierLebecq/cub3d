/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:54:23 by maiboyer          #+#    #+#             */
/*   Updated: 2025/12/04 14:25:49 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_colors.h"
#include "blx_sprite.h"
#include "blx_vec2.h"
#include "cub3d.h"
#include <math.h>

#define COL_CEILING new_color(100, 100, 255)
#define COL_WALL new_color(200, 200, 200)
#define COL_FLOOR new_color(80, 80, 80)

bool handle_input(t_blx *ctx, t_game *game);

bool hit_wall(t_game *game, t_vf2d pos, double angle, double t) {
  double x;
  double y;
  int mx;
  int my;

  x = pos.x + cos(angle) * t;
  y = pos.y + sin(angle) * t;
  mx = (int)x;
  my = (int)y;
  if (mx < 0 || my < 0 || mx >= game->map->w || my >= game->map->h)
    return (true);
  return (get_tile_at(game->map, mx, my) == '1');
}

double cast_single_ray(t_game *game, double angle) {
  t_vf2d pos;
  double t;

  pos.x = game->map->pos.x;
  pos.y = game->map->pos.y;
  t = 0.01;
  while (!hit_wall(game, pos, angle, t) && t < 50.0)
    t += 0.01;
  return (t);
}

t_color get_color(t_blx *ctx, double wall_start, int wall_pixel_pos,
                  char side) {
  t_color out;
  const double percent = (wall_pixel_pos - wall_start) /
                         (ctx->app.size_y - wall_start - wall_start);

  (void)(side);
  out = new_color(0, 0, 0);
  sprite_get_pixel(
      &((t_game *)(ctx->app.data))->tex_no,
      vi2d(0, percent * ((t_game *)(ctx->app.data))->tex_no.height - 1), &out);
  return out;
}

// side = 'N'
// side = 'S'
// side = 'W'
// side = 'E'
void draw_wall(t_blx *ctx, int x, double wall_height, char side) {
  double horizon;
  int wall_start;
  int wall_end;
  int y;
  t_color draw_color;

  horizon = (double)ctx->app.size_y / 2.0;
  wall_start = (int)(horizon - wall_height / 2.0);
  wall_end = (int)(horizon + wall_height / 2.0);
  if (wall_start < 0)
    wall_start = 0;
  if (wall_end >= (int)ctx->app.size_y)
    wall_end = ctx->app.size_y - 1;
  y = 0;
  while (y < (int)ctx->app.size_y) {
    if (y < wall_start)
      draw_color = COL_CEILING;
    else if (y <= wall_end) {
      draw_color = get_color(ctx, wall_start, y, side);
    } else
      draw_color = COL_FLOOR;
    blx_draw(ctx, vi2d(x, y), draw_color);
    y++;
  }
}

void cast_all_rays(t_blx *ctx, t_game *game, double fov_rad,
                   double proj_plane) {
  int i;
  double ray_angle;
  double dist;
  double wall_height;

  i = 0;
  while (i < (int)ctx->app.size_x) {
    ray_angle = game->map->angle - (fov_rad / 2.0) +
                ((double)i / (double)ctx->app.size_x) * fov_rad;
    dist = cast_single_ray(game, ray_angle);
    dist = dist * cos(ray_angle - game->map->angle);
    if (dist < 0.0001)
      dist = 0.0001;
    wall_height = proj_plane / dist;
    draw_wall(ctx, i, wall_height, 'N');
    i++;
  }
}

bool game_loop(t_blx *ctx) {
  t_game *game;
  double fov_rad;
  double proj_plane;

  game = ctx->app.data;
  fov_rad = game->fov * (PI / 180.0);
  proj_plane = ((double)ctx->app.size_x / 2.0) / tan(fov_rad / 2.0);
  if (handle_input(ctx, game))
    return (true);
  blx_clear(ctx, new_color(0x00, 0x00, 0x00));
  cast_all_rays(ctx, game, fov_rad, proj_plane);
  return (false);
}

/* MINIMAP
void	draw_map(t_blx *ctx, t_game *game);
void	draw_player(t_blx *ctx, t_game *game);


bool    hit_wall(t_game *game, double pos_x, double pos_y, double angle, double
t)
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
    blx_draw_line(ctx, vi2d(pos_x * CELLSIZE, pos_y * CELLSIZE),vi2d(X *
CELLSIZE, Y * CELLSIZE), new_color(255, 0, 0));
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

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:54:23 by maiboyer          #+#    #+#             */
/*   Updated: 2025/12/09 16:29:34 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_vec2.h"
#include "cub3d.h"
#include <math.h>

#define COL_CEILING new_color(100, 100, 255)
#define COL_WALL new_color(200, 200, 200)
#define COL_FLOOR new_color(80, 80, 80)

bool handle_input(t_blx *ctx, t_game *game);
t_color get_color(t_blx *ctx, double wall_start, int wall_pixel_pos,
                  t_ray ray) {
  t_color out;
  const double percent = (wall_pixel_pos - wall_start) /
                         (ctx->app.size_y - wall_start - wall_start);
  t_sprite *spr;
  t_game *game;

  game = ctx->app.data;
  if (ray.side == 'N')
    spr = &game->tex_no;
  else if (ray.side == 'S')
    spr = &game->tex_so;
  else if (ray.side == 'W')
    spr = &game->tex_we;
  else
    spr = &game->tex_ea;

  (void)(ray);
  out = new_color(0, 0, 0);
  sprite_get_pixel_normalized(spr, vf2d(ray.tex_x, percent), &out);
  return out;
}

void draw_wall(t_blx *ctx, int x, double wall_height, t_ray ray) {
  double horizon;
  int wall_start;
  int wall_end;
  int y;
  t_color draw_color;

  horizon = (double)ctx->app.size_y / 2.0;
  if (ray.hit_wall) {
    wall_start = (int)(horizon - wall_height / 2.0);
    wall_end = (int)(horizon + wall_height / 2.0);
  } else {
    wall_start = horizon;
    wall_end = 0;
  }
  y = 0;
  while (y < (int)ctx->app.size_y) {
    if (y < wall_start)
      draw_color = COL_CEILING;
    else if (y <= wall_end)
      draw_color = get_color(ctx, wall_start, y, ray);
    else
      draw_color = COL_FLOOR;
    blx_draw(ctx, vi2d(x, y), draw_color);
    y++;
  }
}

void cast_all_rays(t_blx *ctx, t_game *game, double fov_rad,
                   double proj_plane) {
  int i;
  double ray_angle;
  t_ray ray;
  double wall_height;

  i = 0;
  while (i < (int)ctx->app.size_x) {
    ray_angle = game->map->angle - (fov_rad / 2.0) +
                ((double)i / (double)ctx->app.size_x) * fov_rad;
    ray = cast_ray(ctx, game, ray_angle);
    ray.distance *= cos(ray_angle - game->map->angle);
    if (ray.distance < 0.0001)
      ray.distance = 0.0001;
    wall_height = proj_plane / ray.distance;
    draw_wall(ctx, i, wall_height, ray);
    i++;
  }
}

bool game_loop(t_blx *ctx) {
  t_game *game;
  double fov_rad;
  double proj_plane;

  game = ctx->app.data;
  fov_rad = game->fov * (PI / 180.0);
  proj_plane = ((double)(ctx->app.size_x / 2)) / tan(fov_rad / 2);
  if (handle_input(ctx, game))
    return (true);
  blx_clear(ctx, new_color(0x00, 0x00, 0x00));
  cast_all_rays(ctx, game, fov_rad, proj_plane);
  return (false);
}
/*
// UNCOMMENT THIS TO SHOW 2D VIEW
// comment the rest of the file to show 2d view
void draw_map(t_blx *ctx, t_game *game);
void draw_player(t_blx *ctx, t_game *game);

bool hit_wall(t_game *game, double pos_x, double pos_y, double angle,
              double t) {
  double X = pos_x + cos(angle) * t;
  double Y = pos_y + sin(angle) * t;
  return (get_tile_at(game->map, X, Y) == '1');
}

bool game_loop(t_blx *ctx) {
  t_game *game;

  game = ctx->app.data;
  if (handle_input(ctx, game))
    return (true);
  blx_clear(ctx, new_color(0x1E, 0x1E, 0x1E));
  draw_map(ctx, game);
  draw_player(ctx, game);
  t_ray ray = cast_ray(ctx, game, game->map->angle);
  blx_draw_line(
      ctx, vi2d(game->map->pos.x * CELLSIZE, game->map->pos.y * CELLSIZE),
      vi2d((cos(ray.angle) * ray.distance + game->map->pos.x) * CELLSIZE,
           (sin(ray.angle) * ray.distance + game->map->pos.y) * CELLSIZE),
      new_color(255, 0, 0));
  printf("tex_x[%c] = %f\n", ray.side, ray.tex_x);
  return (false);
}
*/

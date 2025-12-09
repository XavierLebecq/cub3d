/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 15:05:30 by maiboyer          #+#    #+#             */
/*   Updated: 2025/12/09 16:30:37 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "cub3d.h"
#include <math.h>

#define MAX_RAY_LENGTH 50.0

static double get_frac_part(double x) { return (x - (long)x); }

static void ray_set_length1d(t_game *game, t_ray_builder *ray) {
  if (ray->direction.x < 0) {
    ray->step_dir.x = -1;
    ray->length1d.x = (game->map->pos.x - ray->current_pos.x) * ray->ssize.x;
  } else {
    ray->step_dir.x = 1;
    ray->length1d.x =
        ((ray->current_pos.x + 1.0) - game->map->pos.x) * ray->ssize.x;
  }
  if (ray->direction.y < 0) {
    ray->step_dir.y = -1;
    ray->length1d.y = (game->map->pos.y - ray->current_pos.y) * ray->ssize.y;
  } else {
    ray->step_dir.y = 1;
    ray->length1d.y =
        ((ray->current_pos.y + 1.0) - game->map->pos.y) * ray->ssize.y;
  }
}

static void ray_step(t_game *game, t_ray_builder *ray) {
  if (ray->length1d.x < ray->length1d.y) {
    ray->current_pos.x += ray->step_dir.x;
    ray->ray.distance = ray->length1d.x;
    ray->length1d.x += ray->ssize.x;
    ray->hit_dir = 'X';
  } else {
    ray->current_pos.y += ray->step_dir.y;
    ray->ray.distance = ray->length1d.y;
    ray->length1d.y += ray->ssize.y;
    ray->hit_dir = 'Y';
  }
  (void)(game);
}

static void ray_set_side(t_game *game, t_ray_builder *builder) {
  (void)(game);
  if (builder->hit_dir == 'X') {
    if (builder->direction.x > 0)
      builder->ray.side = 'W';
    else
      builder->ray.side = 'E';
    builder->ray.tex_x =
        get_frac_part(sin(builder->ray.angle) * builder->ray.distance +
                      (double)(game->map->pos.y));
  } else if (builder->hit_dir == 'Y') {
    if (builder->direction.y > 0)
      builder->ray.side = 'N';
    else
      builder->ray.side = 'S';
    builder->ray.tex_x =
        get_frac_part(cos(builder->ray.angle) * builder->ray.distance +
                      (double)(game->map->pos.x));
  }

  if (builder->ray.side == 'N' || builder->ray.side == 'E')
	builder->ray.tex_x = 1.0 - builder->ray.tex_x;
}

t_ray cast_ray(t_blx *app, t_game *game, double angle) {
  t_ray_builder builder;

  (void)(app);
  while (angle > PI)
    angle -= 2 * PI;
  while (angle < -PI)
    angle += 2 * PI;
  builder.ray.angle = angle;
  builder.current_pos = vi2d(game->map->pos.x, game->map->pos.y);
  builder.direction = vf2d(cos(angle), sin(angle));
  builder.ssize =
      vf2d(sqrt(1.0 + (builder.direction.y / builder.direction.x) *
                          (builder.direction.y / builder.direction.x)),
           sqrt(1.0 + (builder.direction.x / builder.direction.y) *
                          (builder.direction.x / builder.direction.y)));
  ray_set_length1d(game, &builder);
  builder.ray.distance = 0;
  while (builder.ray.distance < MAX_RAY_LENGTH) {
    ray_step(game, &builder);
    /*
    // UNCOMMENT THIS TO SHOW 2D VIEW
    blx_draw_circle(app,
               vi2d((cos(builder.ray.angle) * builder.ray.distance +
                     (double)(game->map->pos.x)) *
                        CELLSIZE,
                    (sin(builder.ray.angle) * builder.ray.distance +
                     (double)(game->map->pos.y)) *
                        CELLSIZE),
               CELLSIZE / 10, new_color(0, 255, 0))
    */
    if (get_tile_at(game->map, builder.current_pos.x, builder.current_pos.y) ==
        '1') {
      builder.ray.hit_wall = true;
      ray_set_side(game, &builder);
      return (builder.ray);
    }
  }
  builder.ray.hit_wall = false;
  builder.ray.side = 0;
  builder.ray.tex_x = 0;
  return (builder.ray);
}

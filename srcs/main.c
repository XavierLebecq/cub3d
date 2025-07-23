/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 14:34:15 by xlebecq           #+#    #+#             */
/*   Updated: 2025/07/23 16:59:18 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_sprite.h"
#include "cub3d.h"
#include "fcntl.h"
#include "get_next_line.h"

bool loop_func(t_blx *app) {
  blx_clear(app, new_color(255, 0, 0));
  blx_draw_sprite_raw(app, vi2d(0, 0), &app->_data.font);
  return false;
}

void free_func(t_blx_app data) { (void)(data); }

char **get_all_lines(const char *file);

int main(int argc, char **argv) {
  t_blx app;
  t_blx_app data;

  (void)(argc--, argv++);
  (void)(argc);

  t_map *map = parse_map(argv[0]);
  if (!map)
    return (printf("Failed to parse map '%s'\n", argv[0]), 1);

  printf("C %d,%d,%d\n", map->col_ceil.r, map->col_ceil.g, map->col_ceil.b);
  printf("F %d,%d,%d\n", map->col_floor.r, map->col_floor.g, map->col_floor.b);
  printf("NO '%s'\n", map->tex_no);
  printf("SO '%s'\n", map->tex_so);
  printf("WE '%s'\n", map->tex_we);
  printf("EA '%s'\n", map->tex_ea);
  printf("\n");
  for (int i = 0; map->data[i]; i++) {
    printf("'%s'\n", map->data[i]);
  }
  printf("\n");
  printf("POS => (%f, %f)\n", map->pos.x, map->pos.y);
  printf("ANG => %f\n", map->angle);
  free_map(map);
  return 0;

  data.data = NULL;
  data.pixel_size = 1;
  data.size_x = 256;
  data.size_y = 256;
  data.title = "hello :)";
  if (blx_initialize(loop_func, free_func, data, &app))
    return ERROR;
  blx_run(app);
}

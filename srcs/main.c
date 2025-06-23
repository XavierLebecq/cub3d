/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 14:34:15 by xlebecq           #+#    #+#             */
/*   Updated: 2025/06/23 19:32:41 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_sprite.h"
#include "cub3d.h"

bool loop_func(t_blx *app) {
  blx_clear(app, new_color(255, 0, 0));
  blx_draw_sprite_raw(app, vi2d(0, 0), &app->_data.font);
  return false;
}

void free_func(t_blx_app data) { (void)(data); }

int main() {
  t_blx app;
  t_blx_app data;

  data.data = NULL;
  data.pixel_size = 1;
  data.size_x = 256;
  data.size_y = 256;
  data.title = "hello :)";
  if (blx_initialize(loop_func, free_func, data, &app))
    return ERROR;
  blx_run(app);
}

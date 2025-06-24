/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 15:04:22 by xlebecq           #+#    #+#             */
/*   Updated: 2025/06/24 14:46:59 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
#define CUB3D_H

#include "blx.h"
#include "libft.h"
#include <stdio.h>

// w: width of the map
// h: height of the map
// data: raw data of the map, data[X] == a line;data[y][x] to get the tile (x,y)
// tex_*: path of the texture
// col_*: color for ceil/floor; set to -1 if not populated
typedef struct s_map {
  int w;
  int h;
  char **data;
  char *tex_no;
  char *tex_so;
  char *tex_ea;
  char *tex_we;
  int col_ceil;
  int col_floor;
} t_map;

/// return `tile` if inbounds, otherwise 0
/// can take NULL from map, and will return 0
char get_tile_at(t_map *map, int x, int y);

/// can take NULL from map, and do nothing.
/// will silently error if out of bound
void set_tile_at(t_map *map, int x, int y, char new_tile);

/// can take NULL
void free_map(t_map *map);
/// return NULL on error
t_map *parse_map(const char *mapfile);

#endif

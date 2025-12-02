/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:01:19 by maiboyer          #+#    #+#             */
/*   Updated: 2025/12/02 15:06:06 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	get_tile_at(t_map *map, int x, int y)
{
	if ((y >= map->h || y < 0) || (x >= map->w || x < 0))
		return ('1');
	if (!map->data[y])
		return ('1');
	return (map->data[y][x]);
}

void	set_tile_at(t_map *map, int x, int y, char tile)
{
	if ((y >= map->h || y < 0) || (x >= map->w || x < 0))
		return ;
	if (!map->data[y])
		return ;
	map->data[y][x] = tile;
}

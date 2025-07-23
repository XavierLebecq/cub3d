/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 16:51:29 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/23 17:18:21 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdio.h>

void	reset_map(t_map *map)
{
	int		x;
	int		y;
	char	tile;
	
	y = -1;
	while (++y < map->h)
	{
		x = -1;
		while (++x < map->w)
		{
			tile = get_tile_at(map, x, y);
			if (tile < 0)
				set_tile_at(map, x, y, -tile);
		}
	}

}

void	flood_fill(t_map *map, int x, int y, bool *is_open) {
	char	tile;

	tile = get_tile_at(map, x, y);
	if (tile < 0)
		return ;
	if (tile == 0)
	{
		printf("%s: map is opened near (%i, %i)\n", map->filename, x, y);
		*is_open = true;
		return ;
	}
	if (tile == '1')
		return ;
	set_tile_at(map, x, y, -tile);
	flood_fill(map, x + 1, y, is_open);
	flood_fill(map, x - 1, y, is_open);
	flood_fill(map, x, y + 1, is_open);
	flood_fill(map, x, y - 1, is_open);
}

bool	is_map_open(t_map *map)
{
	bool	is_open;

	is_open = false;
	flood_fill(map, (int)map->pos.x, (int)map->pos.y, &is_open);
	reset_map(map);
	if (is_open)
		return (false);
	return (true);
}

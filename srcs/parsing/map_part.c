/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_part.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 23:10:02 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/06 15:12:26 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	parse_map_map_inner(t_map *map, char **line, int i, int j);

bool	parse_map_map(t_map *map, char **lines, int i)
{
	int	j;
	int	k;

	j = -1;
	while (lines[++j])
	{
		if (!str_is_only_charset(lines[j], MAP_CHARS))
			return (map_err(map->filename, i + j, "Unknown character in map"));
		k = -1;
		while (lines[j][++k])
		{
			if (ft_strchr("NSWE", lines[j][k]) != NULL)
			{
				if (map->pos.x != -1.f)
					return (map_err(map->filename, i + j, \
						"Duplicate player position"));
				map->pos = vf2d((double)j + 0.5, (double)k + 0.5);
				map->angle = _get_angle(lines[j][k]);
				lines[j][k] = '0';
			}
		}
	}
	return (parse_map_map_inner(map, lines, i, k));
}

static bool	parse_map_map_inner(t_map *map, char **lines, int i, int j)
{
	int	k;

	map->data = ft_calloc(sizeof(char *), j + 1);
	if (!map->data)
		return (map_err(map->filename, i + j, "Allocation error"));
	k = -1;
	while (++k < j)
	{
		map->data[k] = ft_strdup(lines[k]);
		if (!map->data[k])
			return (map_err(map->filename, i + j, "Allocation error"));
	}
	return (true);
}

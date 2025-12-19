/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_part.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 23:10:02 by maiboyer          #+#    #+#             */
/*   Updated: 2025/12/19 14:13:39 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	parse_map_map_inner(t_map *map, char **line, int i, int j);

int	int_max(int lhs, int rhs)
{
	if (lhs < rhs)
		return (rhs);
	return (lhs);
}

// this function will parse the map part of the map
// aka the '1' and '0' that represent the playable area
// we have to do 1 special stuff: if we find an char that is a N|S|W|E we 
// set the player position, and angle depending on the character.
// but if the player position was already set, then we have to report an error
//
// here for every line:
// 		we check that every character is contained 
// 		inside MAP_CHARS (a string that has every chars that makes a valid map)
//
//
// 		then, for every character of the line:
// 			if it is a space -> make it a wall
// 			is it an player position (NSWE)
// 			if yes -> check if the map pos was already set, if yes error
// 				if no -> set player pos + angle
// 				also overrite the char with a floor ('0')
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
			if (lines[j][k] == ' ')
				lines[j][k] = '0';
			if (ft_strchr("NSWE", lines[j][k]) != NULL)
			{
				if (map->pos.x != -1.f)
					return (map_err(map->filename, i + j, "Duplicate player"));
				map->pos = vf2d((double)k + 0.5, (double)j + 0.5);
				map->angle = _get_angle(lines[j][k]);
				lines[j][k] = '0';
			}
		}
		map->w = int_max(k, map->w);
	}
	return (map->h = j, parse_map_map_inner(map, lines, i, j));
}

// this function will just copy the map lines that are from the file 
// into a chartab of its own
static bool	parse_map_map_inner(t_map *map, char **lines, int i, int j)
{
	int	k;

	map->data = ft_calloc(sizeof(char *), j + 1);
	if (!map->data)
		return (map_err(map->filename, i + j, "Allocation error"));
	k = -1;
	while (++k < j)
	{
		map->data[k] = ft_calloc(1, map->w + 1);
		if (!map->data[k])
			return (map_err(map->filename, i + j, "Allocation error"));
		ft_strlcpy(map->data[k], lines[k], map->w + 1);
	}
	return (true);
}

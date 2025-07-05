/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   metadata.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 23:05:28 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/05 23:07:19 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// return true on success
bool	parse_metadata(t_map *map, char **lines)
{
	int	i;

	if (map == NULL || lines == NULL)
		return (false);
	i = 0;
	while (lines[i])
	{
		if (lines[i][0] && str_is_only_charset(lines[i], MAP_CHARS))
			return (parse_map_map(map, &lines[i], i));
		if (!parse_metadata_line(map, lines[i], i))
			return (false);
		i++;
	}
	return (map_err(map->filename, i, "Found EOF while map not fully parsed"));
}

bool	parse_texture(t_map *map, char *line, int i)
{
	int		j;
	char	**slot;

	if (map == NULL || line == NULL)
		return (false);
	slot = NULL;
	if (line[0] == 'N')
		slot = &map->tex_no;
	if (line[0] == 'S')
		slot = &map->tex_so;
	if (line[0] == 'E')
		slot = &map->tex_ea;
	if (line[0] == 'W')
		slot = &map->tex_we;
	if (slot == NULL)
		return (map_err(map->filename, i, "Unknown directive for texture"));
	if (*slot != NULL)
		return (map_err(map->filename, i, "Duplicate textures"));
	j = 2;
	while (ft_isspace(line[j]))
		j++;
	*slot = ft_strdup(&line[j]);
	if (!*slot)
		return (map_err(map->filename, i, "Allocation failure"));
	return (true);
}

bool	parse_color_inner(t_map *map, char *col_str, int i, t_color *out)
{
	char	colors[3][4];
	int		col_idx;
	int		incol_idx;
	char	*next_comma;
	int		cint[3];

	if (!map || !col_str || !out)
		return (false);
	ft_bzero(colors, sizeof(colors));
	col_idx = -1;
	while (++col_idx < 3)
	{
		while (ft_isspace(*col_str))
			col_str++;
		next_comma = ft_strchr(col_str, ',');
		if (next_comma == NULL)
			next_comma = ft_strchr(col_str, 0);
		incol_idx = -1;
		while (++incol_idx < 3 && ft_isdigit(*col_str))
			colors[col_idx][incol_idx] = *(col_str++);
		while (col_str < next_comma)
			if (!ft_isspace(*(col_str++)))
				return (map_err(map->filename, i, "Invalid color format"));
		col_str = next_comma + (*next_comma == ',');
	}
	if (*col_str)
		return (map_err(map->filename, i, \
				"Invalid color format (too many characters)"));
	if (!colors[0][0] || !colors[1][0] || !colors[2][0])
		return (map_err(map->filename, i, \
				"Invalid color format (missing components)"));
	if (col_str[0] == 0 && col_str[-1] == ',')
		return (map_err(map->filename, i, \
				"Invalid color format (extra comma)"));
	cint[0] = ft_atoi(colors[0]);
	cint[1] = ft_atoi(colors[1]);
	cint[2] = ft_atoi(colors[2]);
	if (cint[0] > 255 || cint[1] > 255 || cint[2] > 255)
		return (map_err(map->filename, i, \
				"Invalid color format (out of range)"));
	*out = new_color(cint[0], cint[1], cint[2]);
	return (true);
}

bool	parse_color(t_map *map, char *line, int i)
{
	int		j;
	t_color	*slot;

	if (map == NULL || line == NULL)
		return (false);
	slot = NULL;
	if (line[0] == 'C')
		slot = &map->col_ceil;
	if (line[0] == 'F')
		slot = &map->col_floor;
	if (slot == NULL)
		return (map_err(map->filename, i, "Unknown directive for color"));
	if (slot->a != 0xFF)
		return (map_err(map->filename, i, "Duplicate color"));
	j = 1;
	while (ft_isspace(line[j]))
		j++;
	return (parse_color_inner(map, &line[j], i, slot));
}

bool	parse_metadata_line(t_map *map, char *line, int i)
{
	if (!line)
		return (map_err(map->filename, i, "Fatal Error"));
	if (!line[0])
		return (true);
	if (metadata_is_color(line))
		return (parse_color(map, line, i));
	else if (metadata_is_texture(line))
		return (parse_texture(map, line, i));
	return (map_err(map->filename, i, "Unknown directive for metadata"));
}

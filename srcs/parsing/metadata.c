/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   metadata.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 23:05:28 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/06 15:38:35 by maiboyer         ###   ########.fr       */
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

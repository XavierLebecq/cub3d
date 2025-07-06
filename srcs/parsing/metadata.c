/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   metadata.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 23:05:28 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/06 18:41:22 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// return true on success
//
// on every line: if the line is only chars that are valid for the map part
// 		-> stop everything and handle the map part
// otherwise it must be a metadata line, try an parse it.
// if we arrived at the last line here, it means we never tried to parse the 
// map part, meaning it is an error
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

// for texture, we want to know which texture we want to store
// if we don't find which one -> error
// if the texture we want to store was already set -> error
// 
// then remove the whitespace from the texture path in front, and dup it
// store that.
// voila :)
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

// here: if the line is possibly a color: try to parse a color
//       if the line is possibly a texture: try to parse a texture
//       otherwise -> error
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

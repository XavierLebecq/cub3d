/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 16:37:09 by maiboyer          #+#    #+#             */
/*   Updated: 2025/12/09 14:16:05 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx_colors.h"
#include "blx_vec2.h"
#include "cub3d.h"
#include "get_next_line.h"
#include "libft.h"

#include <fcntl.h>

char	*str_trim_end(const char *str, const char *charset);
bool	str_has_suffix(const char *str, const char *suffix);
bool	parse_map_check_all(t_map *map);
bool	is_map_open(t_map *map);

static t_map	*parse_map_inner(t_map *map, char **all_lines, char *filename)
{
	map->col_ceil = new_color_with_alpha(0, 0, 0, 0xFF);
	map->col_floor = new_color_with_alpha(0, 0, 0, 0xFF);
	map->pos = (t_vf2d){-1.f, -1.f};
	map->filename = filename;
	if (!parse_metadata(map, all_lines))
		return (free_tab(all_lines), free_map(map), NULL);
	free_tab(all_lines);
	if (!is_map_open(map) || map->col_ceil.a == 0xFF \
		|| map->col_floor.a == 0xFF || map->pos.x == -1.f \
		|| !map->tex_ea || !map->tex_no || !map->tex_so || !map->tex_we)
		return (free_map(map), NULL);
	return (map);
}

static char	**get_all_lines(const char *file)
{
	char	**all_lines;
	int		all_lines_size;
	int		fd;
	char	*line;
	char	*line_trimmed;

	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (NULL);
	all_lines = ft_calloc(256, sizeof(char *));
	all_lines_size = 256;
	if (!all_lines)
		return (close(fd), NULL);
	line = get_next_line(fd);
	while (line)
	{
		line_trimmed = ft_strtrim_end(line, " \r\t\n\v\f");
		if (free(line), !line_trimmed)
			return (close(fd), NULL);
		all_lines = add_tab(all_lines, &all_lines_size, line_trimmed);
		if (!all_lines)
			return (close(fd), free(line_trimmed), NULL);
		line = get_next_line(fd);
	}
	return (close(fd), all_lines);
}

t_map	*parse_map(const char *mapfile)
{
	char	**all_lines;
	t_map	*map;
	char	*filename;

	if (!mapfile)
		return (NULL);
	if (!str_has_suffix(mapfile, ".cub"))
		return (map_err(mapfile, 0, "map file doesn't end in .cub"), NULL);
	filename = ft_strdup(mapfile);
	if (!filename)
		return (NULL);
	all_lines = get_all_lines(mapfile);
	if (!all_lines)
		return (free(filename), NULL);
	map = ft_calloc(1, sizeof(*map));
	if (!map)
		return (free(filename), free_tab(all_lines), NULL);
	return (parse_map_inner(map, all_lines, filename));
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 23:07:38 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/05 23:10:19 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <stdio.h>

bool	map_err(const char *name, int line, const char *msg)
{
	printf("cub3D: error while parsing map [%s:%d]: %s\n", name, line + 1, msg);
	return (false);
}

bool	metadata_is_color(char *line)
{
	if (!line)
		return (false);
	return ((line[0] == 'C' || line[0] == 'F') && ft_isspace(line[1]));
}

bool	metadata_is_texture(char *line)
{
	if (!line)
		return (false);
	return (((line[0] == 'N' && line[1] == 'O') || \
			(line[0] == 'S' && line[1] == 'O') || \
			(line[0] == 'E' && line[1] == 'A') || \
			(line[0] == 'W' && line[1] == 'E')) && \
			ft_isspace(line[2]));
}

double	_get_angle(char tile)
{
	if (tile == 'E')
		return (0);
	if (tile == 'W')
		return (PI);
	if (tile == 'N')
		return (-PI / 2.0);
	if (tile == 'S')
		return (PI / 2.0);
	return (0);
}

bool	str_is_only_charset(const char *s, const char *charset)
{
	int	i;

	if (s == NULL || charset == NULL)
		return (false);
	i = 0;
	while (s[i] && ft_strchr(charset, s[i]) != NULL)
		i++;
	return (s[i] == 0);
}

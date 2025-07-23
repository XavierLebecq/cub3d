/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 15:38:20 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/06 18:41:11 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

#define ERR_COL_CHARS "Invalid color format (too many characters)" 
#define ERR_COL_MISS  "Invalid color format (missing components)" 
#define ERR_COL_COMMA "Invalid color format (extra comma)" 
#define ERR_COL_OOR "Invalid color format (out of range)" 

struct	s_color_args {
	t_map	*map;
	int		i;
	char	*col_str;
	char	colors[3][4];
	char	*next_comma;
	int		idxs[2];
};

// in this function we do:
//
// we check that the line has been finished (aka no remaining stuff)
// that every color has a least a single digit inside it (no `,,`)
// that the line is indeed at the end, we don't have a trailing comma
// 	-> "F 1,1,1,"  NOT OK
// 	-> "F 1,1,,"   NOT OK
// 	-> "F 1,1,"    NOT OK
// 	-> "F 1,,1,1"  NOT OK
// 	-> "F 1,1,1 1" NOT OK
//
// 	after these checks we check that the numbers are between 0-255
// 	by converting to ints, than checking.
// 	since the strings are only 3 digits, we don't have to care about
// 	overflowing past INT_MAX and INT_MAX + 255
//
// 	if every check is good, then voila we create the new colors
static bool	_parse_color_end(struct s_color_args args, t_color *out)
{
	int		cint[3];

	if (*args.col_str)
		return (map_err(args.map->filename, args.i, ERR_COL_CHARS));
	if (!args.colors[0][0] || !args.colors[1][0] || !args.colors[2][0])
		return (map_err(args.map->filename, args.i, ERR_COL_MISS));
	if (args.col_str[0] == 0 && args.col_str[-1] == ',')
		return (map_err(args.map->filename, args.i, ERR_COL_COMMA));
	cint[0] = ft_atoi(args.colors[0]);
	cint[1] = ft_atoi(args.colors[1]);
	cint[2] = ft_atoi(args.colors[2]);
	if (cint[0] > 255 || cint[1] > 255 || cint[2] > 255)
		return (map_err(args.map->filename, args.i, ERR_COL_OOR));
	return (*out = new_color(cint[0], cint[1], cint[2]), true);
}

// in this function we do:
//
// for every color components (r,g,b):
// 	- skip every spaces before
// 	- get the next ',' or the end of the string
// 	- extract at most 3 digit from the string
// 	- verify that until the next comma, there are only whitespaces
//
// 	this means that we have three strings now, of at most 3 chars that 
// 	reprensent digits
// 	basically we have: 
// 		a.colors[0] == "rrr", a.colors[1] = "ggg", a.colors[2] = "bbb"
// 	in the next function we pass: 
// 		these strings
// 		the modified input string (modified as in we moved forward into it)
// 	we now call parse_color_end with these argument (and the slot pointer)
static bool	_parse_color_inner(t_map *map, char *col_str, int i, t_color *out)
{
	struct s_color_args	a;

	if (!map || !col_str || !out)
		return (false);
	ft_bzero(&a, sizeof(a));
	a.map = map;
	a.i = i;
	a.col_str = col_str;
	a.idxs[0] = -1;
	while (++a.idxs[0] < 3)
	{
		while (ft_isspace(*a.col_str))
			a.col_str++;
		a.next_comma = ft_strchr(a.col_str, ',');
		if (a.next_comma == NULL)
			a.next_comma = ft_strchr(a.col_str, 0);
		a.idxs[1] = -1;
		while (++a.idxs[1] < 3 && ft_isdigit(*a.col_str))
			a.colors[a.idxs[0]][a.idxs[1]] = *(a.col_str++);
		while (a.col_str < a.next_comma)
			if (!ft_isspace(*(a.col_str++)))
				return (map_err(map->filename, i, "Invalid color format"));
		a.col_str = a.next_comma + (*a.next_comma == ',');
	}
	return (_parse_color_end(a, out));
}

// in this function we do:
// - find which color we want to set (line[0] == 'C' | |line[0] == 'F')
// - check if the color we want to set wasn't already set (slot->a != 0xFF)
// - we skip the whitespace that are between the color selector ('C'||'F') 
// 		and the actual colors 'rrr,ggg,bbb'
// - we go to parse_color_inner with: 
// 		&line[j] == the start of the color description
// 		slot == a pointer to where the color should be stored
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
	return (_parse_color_inner(map, &line[j], i, slot));
}

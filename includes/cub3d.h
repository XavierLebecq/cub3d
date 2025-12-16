/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/08 15:04:22 by xlebecq           #+#    #+#             */
/*   Updated: 2025/12/16 13:47:27 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "blx.h"
# include "blx_sprite.h"
# include "blx_vec2.h"
# include "libft.h"
# include <stdio.h>

# define MAP_CHARS "10 NSWE"

# define PI 3.1415f
# define INC 0.2f
# define ROTATE_SPEED 6.283f
# define SPEED 5
/*
# define CELLSIZE 100
# define PLAYERSIZE 0.2f
*/
// w: width of the map
// h: height of the map
// data: raw data of the map, data[X] == a line;data[y][x] to get the tile (x,y)
// tex_*: path of the texture
// col_*: color for ceil/floor; set to -1 if not populated
typedef struct s_map
{
	int			w;
	int			h;
	char		**data;
	char		*tex_no;
	char		*tex_so;
	char		*tex_ea;
	char		*tex_we;
	t_color		col_ceil;
	t_color		col_floor;
	char		*filename;
	t_vf2d		pos;
	double		angle;
}				t_map;

typedef struct s_game
{
	t_map		*map;
	t_sprite	tex_no;
	t_sprite	tex_so;
	t_sprite	tex_ea;
	t_sprite	tex_we;
	t_vf2d		new_pos;
	double		fov;
	double		timer;
	bool		mouse_enable;
}				t_game;

/// return `tile` if inbounds, otherwise 0
/// can take NULL from map, and will return 0
char			get_tile_at(t_map *map, int x, int y);

/// can take NULL from map, and do nothing.
/// will silently error if out of bound
void			set_tile_at(t_map *map, int x, int y, char new_tile);

/// can take NULL
void			free_map(t_map *map);

/// return NULL on error
t_map			*parse_map(const char *mapfile);

// file: parsing/tab.c
// duplicate a null-terminated chartab using strdup on every element
char			**dup_tab(char **tab);

// file: parsing/tab.c
// add an element to a null-terminated chartab of size `size_in`
// size_in will be updated if the tab is reallocated to fit more data
char			**add_tab(char **tab_in, int *size_in, char *data);

// file: parsing/tab.c
// reallocated a null-terminated chartab of size size_in
char			**realloc_tab(char **tab_in, int size_in, int size_out);

// file: parsing/tab.c
// get the size of a null-terminated chartab
int				get_tabsize(char **tab_in);

// file: parsing/tab.c
// free a null-terminated chartab
void			free_tab(char **tab);

bool			parse_metadata_line(t_map *map, char *line, int i);
bool			parse_color(t_map *map, char *line, int i);
bool			parse_texture(t_map *map, char *line, int i);
bool			parse_metadata(t_map *map, char **lines);

bool			map_err(const char *name, int line, const char *msg);
bool			metadata_is_color(char *line);
bool			metadata_is_texture(char *line);
double			_get_angle(char tile);
bool			str_is_only_charset(const char *s, const char *charset);

bool			parse_map_map(t_map *map, char **lines, int i);

bool			load_textures(t_blx *blx, t_game *game);

// this is the output of the ray function -> use data from this
// distance: distance from the wall
// tex_x: number between 0 and 1 specify which colum of the texture to use
// angle: angle of the ray
// side: char (NSWE) that represent which side was hit
// hit_wall: true if the ray hit a wall, false if ray was too long
typedef struct s_ray
{
	double		distance;
	double		tex_x;
	double		angle;
	char		side;
	bool		hit_wall;
}				t_ray;

// this is used inside the ray function -> never used outside
// ray: the ray struct
// direction: result of (cos(angle), sin(angle))
// current_pos: which tile are we in
// length1d: the of (start.x->hit_point.x, start.y->hit_point.y)
// step_dir: which way are we facing, how to go to next tile (1 or -1)
// ssize: I dont quite remember right now
// hit_dir: char (X or Y) saying that we hit a WALL on the X axis or the Y axis
typedef struct s_ray_builder
{
	t_ray		ray;
	t_vf2d		direction;
	t_vi2d		current_pos;
	t_vf2d		length1d;
	t_vf2d		step_dir;
	t_vf2d		ssize;
	char		hit_dir;
}				t_ray_builder;

t_ray			cast_ray(t_game *game, double angle);

#endif

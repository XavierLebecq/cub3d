/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 16:37:09 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/05 22:24:49 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx_colors.h"
#include "blx_vec2.h"
#include "cub3d.h"
#include "get_next_line.h"
#include "libft.h"

#include <fcntl.h>

char *str_trim_end(const char *str, const char *charset);

char **get_all_lines(const char *file) {
  char **all_lines;
  int all_lines_size;
  int fd;
  char *line;
  char *line_trimmed;

  fd = open(file, O_RDONLY);
  if (fd == -1)
    return (NULL);
  all_lines = ft_calloc(256, sizeof(char *));
  all_lines_size = 256;
  if (!all_lines)
    return (close(fd), NULL);
  line = get_next_line(fd);
  while (line) {
    line_trimmed = ft_strtrim_end(line, " \r\t\n\v\f");
    free(line);
    if (!line_trimmed)
      return (close(fd), NULL);
    line = line_trimmed;
    all_lines = add_tab(all_lines, &all_lines_size, line);
    if (!all_lines)
      return (close(fd), free(line), NULL);
    line = get_next_line(fd);
  }
  close(fd);
  return (all_lines);
}

bool parse_metadata(t_map *map, char **lines);
bool parse_map_check_all(t_map *map);

t_map *parse_map(const char *mapfile) {
  char **all_lines;
  t_map *map;
  char *filename;

  if (!mapfile)
    return (NULL);
  filename = ft_strdup(mapfile);
  if (!filename)
    return (NULL);
  all_lines = get_all_lines(mapfile);
  if (!all_lines)
    return (free(filename), NULL);
  map = ft_calloc(1, sizeof(*map));
  if (!map)
    return (free(filename), free_tab(all_lines), NULL);
  map->col_ceil = new_color_with_alpha(0, 0, 0, 0xFF);
  map->col_floor = new_color_with_alpha(0, 0, 0, 0xFF);
  map->pos = (t_vf2d){-1.f, -1.f};
  map->filename = filename;
  if (!parse_metadata(map, all_lines))
    return (free_tab(all_lines), free_map(map), NULL);
  free_tab(all_lines);
  if (!parse_map_check_all(map))
    return (free_map(map), NULL);
  return (map);
}

bool str_is_only_charset(const char *s, const char *charset) {
  int i;

  if (s == NULL || charset == NULL)
    return (false);
  i = 0;
  while (s[i] && ft_strchr(charset, s[i]) != NULL)
    i++;

  return (s[i] == 0);
}

#if BONUS
#define MAP_CHARS "10 NSWED"
#else
#define MAP_CHARS "10 NSWE"
#endif

bool map_err(const char *name, int line, const char *msg) {
  printf("cub3D: error while parsing map [%s:%d]: %s\n", name, line + 1, msg);
  return (false);
}

bool metadata_is_color(char *line) {
  if (!line)
    return (false);
  return ((line[0] == 'C' || line[0] == 'F') && ft_isspace(line[1]));
}

bool metadata_is_texture(char *line) {
  if (!line)
    return (false);
  return (((line[0] == 'N' && line[1] == 'O') ||
           (line[0] == 'S' && line[1] == 'O') ||
           (line[0] == 'E' && line[1] == 'A') ||
           (line[0] == 'W' && line[1] == 'E')) &&
          ft_isspace(line[2]));
}

bool parse_texture(t_map *map, char *line, int i) {
  int j;
  char **slot;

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

bool parse_color_inner(t_map *map, char *col_str, int i, t_color *out) {
  char colors[3][4];
  int col_idx;
  int incol_idx;
  char *next_comma;
  int cint[3];

  if (!map || !col_str || !out)
    return (false);
  ft_bzero(colors, sizeof(colors));
  col_idx = -1;
  while (++col_idx < 3) {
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
    return (map_err(map->filename, i,
                    "Invalid color format (too many characters)"));
  if (!colors[0][0] || !colors[1][0] || !colors[2][0])
    return (
        map_err(map->filename, i, "Invalid color format (missing components)"));
  if (col_str[0] == 0 && col_str[-1] == ',')
    return (map_err(map->filename, i, "Invalid color format (extra comma)"));

  cint[0] = ft_atoi(colors[0]);
  cint[1] = ft_atoi(colors[1]);
  cint[2] = ft_atoi(colors[2]);
  if (cint[0] > 255 || cint[1] > 255 || cint[2] > 255)
    return (map_err(map->filename, i, "Invalid color format (out of range)"));
  *out = new_color(cint[0], cint[1], cint[2]);
  return (true);
}

bool parse_color(t_map *map, char *line, int i) {
  int j;
  t_color *slot;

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

bool parse_metadata_line(t_map *map, char *line, int i) {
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

#define PI 3.1415f
double _get_angle(char tile) {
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

bool parse_map_check_all(t_map *map) {
  (void)(map);

  return (true);
}

bool parse_map_map(t_map *map, char **lines, int i) {
  int j;
  int k;

  j = -1;
  while (lines[++j]) {
    if (!str_is_only_charset(lines[j], MAP_CHARS))
      return (printf("'%s'\n", lines[j + i]),
              map_err(map->filename, i + j, "Unknown character in map"));
    k = -1;
    while (lines[j][++k]) {
      if (ft_strchr("NSWE", lines[j][k]) != NULL) {
        if (map->pos.x != -1.f)
          return (map_err(map->filename, i + j, "Duplicate player position"));
        map->pos = vf2d((double)j + 0.5, (double)k + 0.5);
        map->angle = _get_angle(lines[j][k]);
        lines[j][k] = '0';
      }
    }
  }
  map->data = ft_calloc(sizeof(char *), j + 1);
  if (!map->data)
    return (map_err(map->filename, i + j, "Allocation error"));
  k = -1;
  while (++k < j) {
    map->data[k] = ft_strdup(lines[k]);
    if (!map->data[k])
      return (map_err(map->filename, i + j, "Allocation error"));
  }
  return (true);
}

// return true on success
bool parse_metadata(t_map *map, char **lines) {
  int i;

  if (map == NULL || lines == NULL)
    return (false);
  i = 0;
  while (lines[i]) {
    if (lines[i][0] && str_is_only_charset(lines[i], MAP_CHARS))
      return (parse_map_map(map, &lines[i], i));
    if (!parse_metadata_line(map, lines[i], i))
      return (false);
    i++;
  }
  // if we arrived here, we are missing a map in the mapfile
  return (map_err(map->filename, i, "Found EOF while map not fully parsed"));
}

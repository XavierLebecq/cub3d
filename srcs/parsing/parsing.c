/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 16:37:09 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/24 16:06:25 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "fcntl.h"
#include "get_next_line.h"
#include "libft.h"

void free_tab(char **tab) {
  int i;

  if (tab == NULL)
    return;
  i = 0;
  while (tab[i])
    free(tab[i]++);
  free(tab);
}

char **realloc_chartab(char **tab_in, int size_in, int size_out) {
  char **out;
  int i;

  out = ft_calloc(size_out, sizeof(char *));
  if (!out)
    return (NULL);
  i = 0;
  while (i < size_in && i < size_out) {
    out[i] = ft_strdup(tab_in[i]);
    if (!out[i])
      return (free_tab(out), free_tab(tab_in), NULL);
    i++;
  }
  free_tab(tab_in);
  return out;
}

int get_tabsize(char **tab_in) {
  int i;

  if (tab_in == NULL)
    return (0);
  i = 0;
  while (tab_in[i])
    i++;
  return i;
}

char **add_tab(char **tab_in, int *size_in, char *data) {
  int size;

  size = get_tabsize(tab_in);
  if (size + 1 >= *size_in) {
    tab_in = realloc_chartab(tab_in, *size_in, 3 * *size_in);
    *size_in *= 3;
  }
  if (tab_in == NULL)
    return NULL;
  tab_in[size] = data;
  return (tab_in);
}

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

t_map *parse_map(const char *mapfile) {
  char **all_lines;
  t_map *map;

  if (!mapfile)
    return (NULL);
  all_lines = get_all_lines(mapfile);
  if (!all_lines)
    return (NULL);
  map = ft_calloc(1, sizeof(*map));
  if (!map)
    return (free_tab(all_lines), NULL);
  map->col_ceil = -1;
  map->col_floor = -1;

  return map;
}

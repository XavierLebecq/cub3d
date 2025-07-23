/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 19:07:25 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/06 18:40:55 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// only call the free function if (ptr != NULL)
static void	xfree_map(void *ptr)
{
	if (ptr == NULL)
		return ;
	free(ptr);
}

// free everything for the map
void	free_map(t_map *map)
{
	if (map == NULL)
		return ;
	free_tab(map->data);
	xfree_map(map->filename);
	xfree_map(map->tex_ea);
	xfree_map(map->tex_no);
	xfree_map(map->tex_so);
	xfree_map(map->tex_we);
	xfree_map(map);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 14:14:06 by maiboyer          #+#    #+#             */
/*   Updated: 2025/12/09 14:45:23 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	load_textures(t_blx *blx, t_game *game)
{
	if (blx_sprite_from_xpm(blx, game->map->tex_ea, &game->tex_ea))
		return (printf("Failed to load texture '%s'\n", \
			game->map->tex_ea), false);
	if (blx_sprite_from_xpm(blx, game->map->tex_we, &game->tex_we))
		return (printf("Failed to load texture '%s'\n", \
			game->map->tex_we), false);
	if (blx_sprite_from_xpm(blx, game->map->tex_no, &game->tex_no))
		return (printf("Failed to load texture '%s'\n", \
			game->map->tex_no), false);
	if (blx_sprite_from_xpm(blx, game->map->tex_so, &game->tex_so))
		return (printf("Failed to load texture '%s'\n", \
			game->map->tex_so), false);
	return (true);
}

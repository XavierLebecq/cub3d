/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collision.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 21:41:01 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/23 18:08:45 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static inline bool	is_wall_for_player(t_game *game, t_vf2d pos)
{
	bool	is_wall;

	is_wall = false;
	is_wall |= get_tile_at(game->map, pos.x, pos.y) == '1';
	is_wall |= get_tile_at(game->map, pos.x + INC, pos.y) == '1';
	is_wall |= get_tile_at(game->map, pos.x - INC, pos.y) == '1';
	is_wall |= get_tile_at(game->map, pos.x, pos.y + INC) == '1';
	is_wall |= get_tile_at(game->map, pos.x, pos.y - INC) == '1';
	is_wall |= get_tile_at(game->map, pos.x + INC, pos.y + INC) == '1';
	is_wall |= get_tile_at(game->map, pos.x + INC, pos.y - INC) == '1';
	is_wall |= get_tile_at(game->map, pos.x - INC, pos.y + INC) == '1';
	is_wall |= get_tile_at(game->map, pos.x - INC, pos.y - INC) == '1';
	return (is_wall);
}

void	perform_collision(t_blx *ctx, t_game *game)
{
	(void)(ctx);
	if (!is_wall_for_player(game, vf2d(game->new_pos.x, game->map->pos.y)))
		game->map->pos.x = game->new_pos.x;
	if (!is_wall_for_player(game, vf2d(game->map->pos.x, game->new_pos.y)))
		game->map->pos.y = game->new_pos.y;
}

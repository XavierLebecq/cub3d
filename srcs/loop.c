/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:54:23 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/23 18:13:47 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "blx.h"

bool	handle_input(t_blx *ctx, t_game *game);
void	draw_map(t_blx *ctx, t_game *game);
void	draw_player(t_blx *ctx, t_game *game);

bool	game_loop(t_blx *ctx)
{
	t_game	*game;

	game = ctx->app.data;
	if (handle_input(ctx, game))
		return (true);
	blx_clear(ctx, new_color(0x1E, 0x1E, 0x1E));
	draw_map(ctx, game);
	draw_player(ctx, game);
	return (false);
}

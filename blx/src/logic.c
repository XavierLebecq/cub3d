/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   logic.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/15 18:06:06 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 17:50:50 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_key.h"
#include "blx_inputs.h"
#include "blx_sprite.h"

#include <mlx.h>
#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>

void	_blx_get_mouse_pos(t_blx *blx);

static void	blx_stop(t_blx *app)
{
	mlx_loop_end(app->mlx);
	blx_free(*app);
	exit(0);
}

void	blx_post_func(t_blx *ctx)
{
	unsigned int	idx;

	idx = 0;
	while (idx < sizeof(*ctx->inputs.keysyms_pressed) && \
		idx < sizeof(*ctx->inputs.keysyms_held))
	{
		ctx->inputs.keysyms_held->inner[idx] |= \
			ctx->inputs.keysyms_pressed->inner[idx];
		ctx->inputs.keysyms_pressed->inner[idx] = 0;
		idx++;
	}
	idx = 0;
	while (idx < sizeof(*ctx->inputs.keysyms_pressed))
		ctx->inputs.keysyms_pressed->inner[idx++] = 0;
	idx = 0;
	while (idx < sizeof(*ctx->inputs.keysyms_released))
		ctx->inputs.keysyms_released->inner[idx++] = 0;
}

int	blx_loop_func(t_blx *ctx)
{
	struct timeval	now;
	struct timeval	diff;

	gettimeofday(&now, NULL);
	if (now.tv_usec < ctx->_data.timer.tv_usec)
	{
		diff.tv_sec = now.tv_sec - ctx->_data.timer.tv_sec - 1;
		diff.tv_usec = now.tv_usec - ctx->_data.timer.tv_usec + 1000000;
	}
	else
	{
		diff.tv_sec = now.tv_sec - ctx->_data.timer.tv_sec;
		diff.tv_usec = now.tv_usec - ctx->_data.timer.tv_usec;
	}
	_blx_get_mouse_pos(ctx);
	ctx->elapsed = ((double)diff.tv_sec) + ((double)diff.tv_usec / 1000000.0);
	ctx->_data.timer = now;
	mlx_put_image_to_window(ctx->mlx, ctx->win, ctx->_data.screen.img, 0, 0);
	if (ctx->_data.exit || ctx->func(ctx))
	{
		blx_stop(ctx);
		return (0);
	}
	blx_post_func(ctx);
	return (0);
}

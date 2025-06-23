/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blx.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/14 18:01:06 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 19:29:52 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_handlers.h"
#include "blx_inputs.h"
#include "blx_sprite.h"
#include "blx_xdata.h"
#include "blx_error.h"

#include <mlx.h>
#include <stdio.h>
#include <stdlib.h>

t_error	blx_create_fontsheet(t_blx *app);
void	free_input_manager(t_blx_input inputs);

t_error	blx_initialize(t_run_function func, t_free_function free_fn, \
						t_blx_app data, t_blx *ctx)
{
	*ctx = (t_blx){.func = func, .app = data, .mem_free = free_fn};
	ctx->mlx = mlx_init();
	if (ctx->mlx == NULL)
		return (ERROR);
	if (create_inputs_manager(ctx))
		return (mlx_destroy_display(ctx->mlx), free(ctx->mlx), ERROR);
	if (blx_sprite_new(ctx, data.size_x * data.pixel_size, \
						data.size_y * data.pixel_size, &ctx->_data.screen))
		return (free_input_manager(ctx->inputs), \
			mlx_destroy_display(ctx->mlx), free(ctx->mlx), ERROR);
	if (blx_create_fontsheet(ctx))
		return (free_input_manager(ctx->inputs), \
			blx_sprite_free(ctx->_data.screen), \
			mlx_destroy_display(ctx->mlx), free(ctx->mlx), ERROR);
	ctx->win = mlx_new_window(ctx->mlx, data.size_x * data.pixel_size, \
							data.size_y * data.pixel_size, data.title);
	if (ctx->win == NULL)
		return (free_input_manager(ctx->inputs), \
			blx_sprite_free(ctx->_data.screen), \
			blx_sprite_free(ctx->_data.font), mlx_destroy_display(ctx->mlx),
			free(ctx->mlx), ERROR);
	printf("NO)ERROR\n");
	return (NO_ERROR);
}

void	blx_run(t_blx app)
{
	mlx_do_key_autorepeatoff(app.mlx);
	mlx_hook(app.win, KEYPRESS, KEYPRESSMASK, &blx_key_pressed_handler, &app);
	mlx_hook(app.win, KEYRELEASE, KEYRELEASEMASK, &blx_key_released_handler, \
			&app);
	mlx_hook(app.win, DESTROYNOTIFY, NOEVENTMASK, &blx_key_exit_handler, &app);
	mlx_loop_hook(app.mlx, &blx_loop_func, &app);
	mlx_loop(app.mlx);
}

void	blx_free(t_blx app)
{
	blx_sprite_free(app._data.screen);
	blx_sprite_free(app._data.font);
	mlx_do_key_autorepeaton(app.mlx);
	if (app.mem_free)
		app.mem_free(app.app);
	if (app.win)
		mlx_destroy_window(app.mlx, app.win);
	if (app.mlx)
	{
		mlx_destroy_display(app.mlx);
		free(app.mlx);
	}
	free(app.inputs.keysyms_held);
	free(app.inputs.keysyms_pressed);
	free(app.inputs.keysyms_released);
}

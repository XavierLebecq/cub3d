/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blx_handlers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/21 17:44:55 by maiboyer          #+#    #+#             */
/*   Updated: 2025/12/16 13:42:50 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_handlers.h"
#include "blx_key.h"
#include <mlx.h>
#include <stdio.h>

int	blx_key_pressed_handler(t_keysym keysym, t_blx *ctx)
{
	unsigned int	idx;

	idx = keysym_to_bit_index(keysym);
	if (idx >= sizeof(*ctx->inputs.keysyms_pressed))
		return (0);
	if (is_key_held(ctx, idx))
		return (0);
	ctx->inputs.keysyms_pressed->inner[idx] = true;
	return (1);
}

int	blx_key_released_handler(t_keysym keysym, t_blx *ctx)
{
	unsigned int	idx;

	idx = keysym_to_bit_index(keysym);
	if (idx >= sizeof(*ctx->inputs.keysyms_pressed))
		return (0);
	ctx->inputs.keysyms_held->inner[idx] = false;
	ctx->inputs.keysyms_pressed->inner[idx] = false;
	ctx->inputs.keysyms_released->inner[idx] = true;
	return (1);
}

int	blx_key_exit_handler(t_blx *app)
{
	app->_data.exit = true;
	return (1);
}

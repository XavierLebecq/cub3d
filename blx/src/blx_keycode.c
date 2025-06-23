/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blx_keycode.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/14 15:07:52 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 17:49:26 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_key.h"

unsigned int	keysym_to_bit_index(t_keysym key)
{
	if (key < 0xff00)
		return ((((unsigned int)key) & 0xff) + 0x0000);
	if (key >= 0xff00)
		return ((((unsigned int)key) & 0xff) + 0x0100);
	return (0);
}

bool	get_key(t_keystorage *key_storage, t_keysym keysym)
{
	unsigned int	index;

	index = keysym_to_bit_index(keysym);
	if (index == 0 || index / 8 > sizeof(*key_storage))
		return (false);
	return (!!(key_storage->inner[index / 8] & (1 << (index % 8))));
}

bool	is_key_pressed(t_blx *ctx, t_keysym key)
{
	return (get_key(ctx->inputs.keysyms_pressed, key));
}

bool	is_key_held(t_blx *ctx, t_keysym key)
{
	return (get_key(ctx->inputs.keysyms_held, key));
}

bool	is_key_released(t_blx *ctx, t_keysym key)
{
	return (get_key(ctx->inputs.keysyms_released, key));
}

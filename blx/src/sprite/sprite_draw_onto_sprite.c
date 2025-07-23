/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_draw_onto_sprite.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/26 19:33:22 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 17:55:35 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_colors.h"
#include "blx_sprite.h"
#include "blx_vec2.h"

void	sprite_draw_onto(t_sprite *dest, t_vi2d pos, t_sprite *source)
{
	t_vi2d	p;
	t_color	col;

	p.y = 0;
	while (p.y < source->height)
	{
		p.x = 0;
		while (p.x < source->width)
		{
			sprite_get_pixel(source, p, &col);
			sprite_draw(dest, vi2d_add(pos, p), col);
			p.x++;
		}
		p.y++;
	}
}

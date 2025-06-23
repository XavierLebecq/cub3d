/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blx_create_fontsheet.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/27 19:18:44 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 23:05:28 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_sprite.h"
#include "blx_vec2.h"
#include "blx_font_sheet_data.h"
#include <stdio.h>
#include <stdlib.h>

static void	blx_construct_fontsheet(t_blx *app, const char data[])
{
	int				y;
	int				x;
	unsigned char	pix;

	y = 0;
	while (y < FONT_HEIGHT)
	{
		x = 0;
		while (x < FONT_WIDTH)
		{
			pix = 0;
			if (data[y * FONT_WIDTH + x] == '.')
				pix = 255;
			sprite_draw(&app->_data.font, vi2d(x, y), new_color(pix, pix, pix));
			x++;
		}
		y++;
	}
}

t_error	blx_create_fontsheet(t_blx *app)
{
	if (blx_sprite_new(app, FONT_WIDTH, FONT_HEIGHT, &app->_data.font))
		return (ERROR);
	blx_construct_fontsheet(app, blx_get_font_data());
	return (NO_ERROR);
}

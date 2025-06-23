/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   new_image.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/21 21:59:04 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 17:55:29 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_colors.h"
#include "blx_sprite.h"
#include <mlx.h>
#include <stdio.h>

t_error	blx_sprite_from_xpm(t_blx *ctx, char * path, t_sprite *out)
{
	t_sprite	spr;
	int		bpp;
	int		size_line;
	int		endian;

	spr.ctx = ctx;
	spr.img = mlx_xpm_file_to_image(ctx->mlx, path, &spr.width, &spr.height);
	if (spr.img == NULL)
		return (ERROR);
	spr.data = (unsigned char *)mlx_get_data_addr(spr.img, &bpp, &size_line, &endian);
	spr.bpp = bpp;
	spr.line_size = (unsigned int)size_line;
	spr.big_endian = endian == 1;
	return (*out = spr, NO_ERROR);
}

t_error	blx_sprite_new(t_blx *ctx, int width, int height, t_sprite *out)
{
	t_sprite	spr;
	int		bpp;
	int		size_line;
	int		endian;

	spr.ctx = ctx;
	spr.img = mlx_new_image(ctx->mlx, width, height);
	if (spr.img == NULL)
		return (ERROR);
	spr.data = (unsigned char *)mlx_get_data_addr(spr.img, &bpp, &size_line, &endian);
	spr.bpp = bpp;
	spr.line_size = (unsigned int)size_line;
	spr.big_endian = endian == 1;
	spr.width = width;
	spr.height = height;
	return (*out = spr, NO_ERROR);
}

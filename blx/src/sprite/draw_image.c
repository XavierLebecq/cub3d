/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_image.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/21 22:43:04 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 17:53:41 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_colors.h"
#include "blx_sprite.h"
#include <mlx.h>

void	blx_draw_sprite_raw(t_blx *ctx, t_vi2d pos, t_sprite *img)
{
	mlx_put_image_to_window(ctx->mlx, ctx->win, img->img, pos.x, pos.y);
}

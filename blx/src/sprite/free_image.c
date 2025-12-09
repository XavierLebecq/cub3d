/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_image.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/21 22:40:12 by maiboyer          #+#    #+#             */
/*   Updated: 2025/12/09 14:31:38 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_sprite.h"
#include <mlx.h>
#include <stdio.h>

void	blx_sprite_free(t_sprite img)
{
	if (img.ctx && img.ctx->mlx && img.img)
		mlx_destroy_image(img.ctx->mlx, img.img);
}

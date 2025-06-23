/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blx_create_fontsheet.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/27 19:18:44 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 17:47:28 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx.h"
#include "blx_sprite.h"
#include <stdio.h>
#include <stdlib.h>

#define FONT_SHEET_PATH "textures/font.xpm"

t_error	blx_create_fontsheet(t_blx *app)
{
	if (blx_sprite_from_xpm(app, FONT_SHEET_PATH, &app->_data.font))
		return (ERROR);
	return (NO_ERROR);
}

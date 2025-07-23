/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blx_colors.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/13 17:49:02 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 23:07:45 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BLX_COLORS_H
# define BLX_COLORS_H

typedef __attribute__((aligned(4))) struct s_color
{
	unsigned char	r;
	unsigned char	b;
	unsigned char	g;
	unsigned char	a;
}		t_color;

/// @brief Create a new color with an specified alpha channel
/// @param r the red channel
/// @param g the green channel
/// @param b the blue channel
/// @param alpha the alpha channel
/// @return the resulting color
static inline t_color	new_color_with_alpha(\
	unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
	return ((t_color){.r = r, .b = b, .g = g, .a = a});
}

/// @brief Create a new color
/// @param r the red channel
/// @param g the green channel
/// @param b the blue channel
/// @return the resulting color
static inline t_color	new_color(\
	unsigned char r, unsigned char g, unsigned char b)
{
	return (new_color_with_alpha(r, g, b, 0x00));
}

#endif

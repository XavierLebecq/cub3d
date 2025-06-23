/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blx_inputs.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/13 17:38:22 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 17:45:33 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INPUTS_H
# define INPUTS_H

# include "blx_error.h"
# include "blx_vec2.h"

# ifndef BLX_H

typedef struct s_blx	t_blx;

# endif

typedef struct s_keystorage t_keystorage;
struct s_keystorage {
	unsigned char inner[1024];
};

typedef struct s_blx_input
{
	t_keystorage	*keysyms_pressed;
	t_keystorage	*keysyms_held;
	t_keystorage	*keysyms_released;
	unsigned char	mouse;
	t_vi2d			mouse_pos;
	t_vi2d			mouse_old_pos;

}						t_blx_input;

/// @brief Create an input manager
/// @param ctx the BLX context
/// @return the created input manager
/// @note this is an internal function, you should not call it yourself
t_error				create_inputs_manager(t_blx *ctx);

#endif

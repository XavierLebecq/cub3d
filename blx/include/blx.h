/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blx.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/13 17:05:45 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 17:43:57 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BLX_H
# define BLX_H

# include "blx_error.h"
# include "blx_key.h"
# include "blx_colors.h"
# include "blx_inputs.h"
# include "blx_sprite.h"
# include "blx_vec2.h"

# include <sys/time.h>
# include <stdbool.h>


typedef struct s_blx		t_blx;

typedef struct s_blx_app
{
	char *					title;
	unsigned int     					size_x;
	unsigned int     					size_y;
	unsigned int     					pixel_size;
	void					*data;
}							t_blx_app;

typedef bool				(*t_run_function)(t_blx *ctx);
typedef void				(*t_free_function)(t_blx_app app);

typedef enum e_draw_mode
{
	REPLACE,
	MASK,
	ALPHA,
}							t_draw_mode;

typedef struct s_blx_data
{
	struct timeval			timer;
	t_sprite				screen;
	bool					exit;
	t_draw_mode				draw_mode;
	t_sprite				font;
}							t_blx_data;

typedef struct s_blx
{
	float					elapsed;
	void					*mlx;
	void					*win;
	t_blx_input				inputs;
	t_run_function			func;
	t_free_function			mem_free;
	t_blx_app				app;
	t_blx_data				_data;
}							t_blx;

/// @brief The main loop function
/// @param ctx the BLX context
/// @note this is the function that will be called every frame
/// @note this is an internal function, you should not call it yourself
int							blx_loop_func(t_blx *ctx);

/// @brief Initialize the BLX context
/// @param func the main loop function
/// @param free_fn the free function
/// @param data the application data
/// @return 
t_error						blx_initialize(t_run_function func, \
						t_free_function free_fn, t_blx_app data, t_blx *ctx);

/// @brief Draw a sprite onto the screen
/// @param app The blx context
/// @param pos The position to draw the sprite at
/// @param spr Th sprite to draw
void						draw_sprite(t_blx *app, t_vi2d pos, t_sprite *spr);

/// @brief is the key pressed
/// @param ctx the BLX context
/// @param input the key to check
/// @return true if the key is pressed, false otherwise
bool						is_key_pressed(t_blx *ctx, t_keysym input);

/// @brief is the key held
/// @param ctx the BLX context
/// @param input the key to check
/// @return true if the key is held, false otherwise
bool						is_key_held(t_blx *ctx, t_keysym input);

/// @brief is the key released
/// @param ctx the BLX context
/// @param input the key to check
/// @return true if the key is released, false otherwise
bool						is_key_released(t_blx *ctx, t_keysym input);

/// @brief Start the game
/// @param app the BLX context
void						blx_run(t_blx app);

/// @brief Free the game
/// @param app the BLX context
void						blx_free(t_blx app);

/// @brief Draw a pixel onto the screen
/// @param app the BLX context
/// @param pos the position to draw the pixel at
/// @param col the color of the pixel
void						blx_draw(t_blx *app, t_vi2d pos, t_color col);

/// @brief Clear the screen with a color
/// @param app the BLX context
/// @param col the color to clear the screen with
void						blx_clear(t_blx *app, t_color col);

/// @brief Draw a sprite onto another sprite
/// @param dest the sprite to be drawn onto
/// @param pos the position to draw the sprite at
/// @param source the sprite to draw
void						sprite_draw_onto(t_sprite *dest, t_vi2d pos,
								t_sprite *source);

/// @brief Draw a string onto the screen
/// @param app the BLX context
/// @param pos the position to draw the string at
/// @param s the string to draw
/// @param col  the color of the string
void						blx_draw_string(t_blx *app, t_vi2d pos,
								const char * s, t_color col);

static inline t_draw_mode	get_draw_mode(t_blx *app)
{
	return (app->_data.draw_mode);
}

static inline void	set_draw_mode(t_blx *app, t_draw_mode mode)
{
	app->_data.draw_mode = mode;
}

void						blx_draw_circle(t_blx *app, \
								t_vi2d center, int r, t_color col);
void						blx_draw_line(t_blx *ctx, \
								t_vi2d p1, t_vi2d p2, t_color col);
void						blx_draw_rect(t_blx *ctx, \
								t_vi2d p1, t_vi2d p2, t_color col);
void						blx_fill_rect(t_blx *ctx, \
								t_vi2d p1, t_vi2d p2, t_color col);

t_vi2d						blx_get_mouse_delta(t_blx *blx);
void						blx_set_mouse_pos(t_blx *blx, t_vi2d pos);

#endif

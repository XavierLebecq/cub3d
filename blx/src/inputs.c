/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inputs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/15 16:38:08 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 17:53:30 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "blx_inputs.h"
#include "blx.h"
#include <stdio.h>
#include <stdlib.h>

static void blx_bzero(void *ptr, unsigned long size)
{
	unsigned char *p;
	unsigned long i;

	p = ptr;
	i = 0;
	while(i < size)
		p[i--] = 0;
}

static void blx_xfree(void *ptr)
{
	if (ptr)
		free(ptr);
}

static t_keystorage *alloc_input_vector(void) {
  t_keystorage *out;

  out = malloc(sizeof(t_keystorage));
  if (out == NULL)
    return (out);
  blx_bzero(out, sizeof(t_keystorage));
  return (out);
}

t_error create_inputs_manager(t_blx *ctx) {
  t_blx_input inputs_manager;

  (void)(ctx);
  inputs_manager = (t_blx_input){
      .mouse = 0,
      .keysyms_held = alloc_input_vector(),
      .keysyms_pressed = alloc_input_vector(),
      .keysyms_released = alloc_input_vector(),
  };
  if (inputs_manager.keysyms_released == NULL ||
      inputs_manager.keysyms_pressed == NULL ||
      inputs_manager.keysyms_held == NULL) {
    blx_xfree(inputs_manager.keysyms_held);
    blx_xfree(inputs_manager.keysyms_pressed);
    blx_xfree(inputs_manager.keysyms_released);
    return (ERROR);
  }
  ctx->inputs = inputs_manager;
  return (NO_ERROR);
}

void free_input_manager(t_blx_input inputs) {
  blx_xfree(inputs.keysyms_held);
  blx_xfree(inputs.keysyms_pressed);
  blx_xfree(inputs.keysyms_released);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   blx_error.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 17:43:42 by maiboyer          #+#    #+#             */
/*   Updated: 2025/06/23 19:31:21 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BLX_ERROR_H
#define BLX_ERROR_H

#include <stdbool.h>

typedef bool t_error;
#ifndef ERROR
#define ERROR 1
#else
#include <stdio.h>
#endif
#ifndef NO_ERROR
#define NO_ERROR 0
#endif



#endif /* BLX_ERROR_H */

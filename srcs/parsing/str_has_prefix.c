/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_has_prefix.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 17:22:33 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/23 17:27:16 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdbool.h>
#include "libft.h"

bool	str_has_suffix(const char *str, const char *suffix)
{
	int	len_str;
	int	len_suffix;

	if (!str || !suffix)
		return (false);
	len_str = ft_strlen(str);
	len_suffix = ft_strlen(suffix);

	if (len_str < len_suffix)
		return (false);
	return (ft_strncmp(&str[len_str - len_suffix], suffix, len_suffix) == 0);
}


/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tab.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maiboyer <maiboyer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 17:00:54 by maiboyer          #+#    #+#             */
/*   Updated: 2025/07/05 22:52:06 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "get_next_line.h"
#include "libft.h"

#include <fcntl.h>

void	free_tab(char **tab)
{
	int	i;

	if (tab == NULL)
		return ;
	i = 0;
	while (tab[i])
		free(tab[i++]);
	free(tab);
}

char	**realloc_tab(char **tab_in, int size_in, int size_out)
{
	char	**out;
	int		i;

	out = ft_calloc(size_out, sizeof(char *));
	if (!out)
		return (NULL);
	i = 0;
	while (i < size_in && i < size_out)
	{
		out[i] = ft_strdup(tab_in[i]);
		if (!out[i])
			return (free_tab(out), free_tab(tab_in), NULL);
		i++;
	}
	free_tab(tab_in);
	return (out);
}

int	get_tabsize(char **tab_in)
{
	int	i;

	if (tab_in == NULL)
		return (0);
	i = 0;
	while (tab_in[i])
		i++;
	return (i);
}

char	**add_tab(char **tab_in, int *size_in, char *data)
{
	int	size;

	size = get_tabsize(tab_in);
	if (size + 1 >= *size_in)
	{
		tab_in = realloc_tab(tab_in, *size_in, 3 * *size_in);
		*size_in *= 3;
	}
	if (tab_in == NULL)
		return (NULL);
	tab_in[size] = data;
	return (tab_in);
}

char	**dup_tab(char **tab)
{
	char	**out;
	int		i;
	int		j;

	if (tab == NULL)
		return (NULL);
	i = 0;
	while (tab[i])
		i++;
	out = ft_calloc(sizeof(char *), i);
	if (out == NULL)
		return (NULL);
	j = 0;
	while (j < i)
	{
		out[j] = ft_strdup(tab[j]);
		if (out[j] == NULL)
			return (free_tab(out), NULL);
	}
	return (out);
}

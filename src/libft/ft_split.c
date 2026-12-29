/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/01 03:51:36 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/19 18:46:38 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	**getsplit(char const *s, char c, int *count, size_t *i)
{
	char	**split;

	if (!s)
		return (NULL);
	*i = 0;
	*count = 0;
	while (*s)
	{
		while (*s && *s == c)
			s++;
		while (*s && *s != c)
			s++;
		while (*s && *s == c)
			s++;
		(*count)++;
	}
	split = malloc(((*count) + 1) * sizeof(char *));
	return (split);
}

int	wordsize(const char *s, char c, size_t *i)
{
	size_t	w_size;

	w_size = 0;
	while (s[*i] == c && s[*i])
		(*i)++;
	while (s[*i] != c && s[*i])
	{
		(*i)++;
		w_size++;
	}
	return (w_size);
}

int	arr_size(char **arr)
{
	int	i;

	i = 0;
	if (!arr || !*arr)
		return (0);
	while (arr[i])
		i++;
	return (i);
}

void	free_array_index(char **arr, int e)
{
	if (!arr || !*(arr))
		return ;
	while (e >= 0)
	{
		free(arr[e]);
		arr[e] = NULL;
		e--;
	}
	free(arr);
	arr = NULL;
}

char	**ft_split(const char *s, char c)
{
	size_t	i;
	size_t	w_size;
	int		e;
	int		elements;
	char	**split;

	e = -1;
	split = getsplit(s, c, &elements, &i);
	if (!split)
		return (NULL);
	while (s[i] && e < elements + 1)
	{
		w_size = wordsize(s, c, &i);
		if (!w_size)
			break ;
		split[++e] = malloc((w_size + 1) * sizeof(char));
		if (!split[e])
		{
			free_array_index(split, e);
			return (NULL);
		}
		ft_strlcpy(split[e], s + i - w_size, w_size);
	}
	split[e + 1] = NULL;
	return (split);
}

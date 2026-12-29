/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_token.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 23:56:55 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/19 18:44:03 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	skip_space(char *str)
{
	int	i;

	i = 0;
	while (str[i] && ft_isspace(str[i]))
	{
		i++;
		if (str[i] != ' ')
		{
			return (i);
		}
	}
	return (i);
}

int	is_token(char c)
{
	if (c == '|' || c == '<' || c == '>')
	{
		return (1);
	}
	return (0);
}

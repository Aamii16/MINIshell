/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putendl_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 15:02:31 by amzahir           #+#    #+#             */
/*   Updated: 2025/07/08 01:58:09 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_putendl_fd(char *s, int fd)
{
	if (!s)
		return (0);
	while (*s)
	{
		if (-1 == write(fd, s, 1))
			return (0);
		s++;
	}
	if (-1 == write(fd, "\n", 1))
		return (0);
	return (1);
}

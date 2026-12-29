/* ************************************************************************** */
/*					                                                          */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amzahir <amzahir@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 18:12:41 by amzahir           #+#    #+#             */
/*   Updated: 2025/08/02 00:16:23 by amzahir          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <error.h>
# include <limits.h>
# include <stdarg.h>
# include <stdint.h>
# include <stdlib.h>
# include <unistd.h>

int		ft_isspace(char c);
int		skip_space(char *str);
int		is_token(char c);
size_t	ft_strlen(const char *s);
int		ft_strncmp(const char *s, const char *d, size_t n);
char	*ft_strchr(const char *d, int c);
size_t	ft_strlcpy(char *d, const char *s, size_t n);
char	*ft_strjoin(const char *s1, const char *s2);
char	*ft_strjoin_free(char *s1, char *s2, int i, int j);
char	*ft_strjoin_char(char *s1, char c);
char	*ft_strdup(const char *s1);
char	**ft_split(const char *s, char c);
size_t	ft_strlcat(char *dst, const char *src, size_t size);
int		ft_strcmp(const char *s1, const char *s2);
int		ft_atoi(const char *str);
int		arr_size(char **arr);
void	free_array_index(char **arr, int e);
char	*ft_substr(char const *s, unsigned int start, size_t len);
void	ft_putchar(char c);
void	*ft_memcpy(void *dest, const void *src, size_t n);
void	ft_putptr(int fd, unsigned long p, char *base, int **size);
int		ft_printf_putstr(int fd, char *s);
void	ft_putnbr_base(int fd, long long nb, char *base, int **size);
void	check_format(int fd, const char *fmt, va_list ap, int *size);
int		ft_printf(int fd, const char *fmt, ...);
int		ft_isalnum(int c);
int		ft_isalpha(int c);
int		ft_isdigit(int c);
char	*ft_itoa(int n);
void	*ft_memset(void *b, int c, size_t len);
void	ft_bzero(void *s, size_t n);

#endif

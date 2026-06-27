/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <hko-ko@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 16:05:45 by hko-ko            #+#    #+#             */
/*   Updated: 2025/10/12 09:45:46 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i] != '\0')
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s != '\0')
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char )c == '\0')
		return ((char *)s);
	return (NULL);
}

char	*ft_strjoin(const char *s1, const char *s2)
{
	size_t	i;
	size_t	j;
	size_t	lg1;
	size_t	lg2;
	char	*jn;

	i = 0;
	j = 0;
	lg1 = ft_strlen(s1);
	lg2 = ft_strlen(s2);
	jn = malloc(lg1 + lg2 + 1);
	if (!jn)
		return (NULL);
	while (i < lg1)
	{
		jn[i] = s1[i];
		i++;
	}
	while (j < lg2)
		jn[i++] = s2[j++];
	jn[i] = '\0';
	return (jn);
}

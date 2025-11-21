/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aktsuji <aktsuji@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 15:08:50 by aktsuji           #+#    #+#             */
/*   Updated: 2025/11/21 16:34:37 by aktsuji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	int	length;

	length = 0;
	while (s[length] != '\0')
		length++;
	return (length);
}

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	i;

	if (size == 0)
		return (ft_strlen(src));
	i = 0;
	while (src[i] != '\0' && i < size - 1)
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (ft_strlen(src));
}

char	*ft_strdup(const char *s)
{
	char	*duplicated_str;
	size_t	duplicate_size;

	if (s == NULL)
		NULL;
	duplicate_size = ft_strlen(s) + 1;
	duplicated_str = (char *)malloc(duplicate_size);
	if (duplicated_str == NULL)
		return (NULL);
	ft_strlcpy(duplicated_str, s, duplicate_size);
	return (duplicated_str);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	size;
	char	*joined_str;

	size = ft_strlen(s1) + ft_strlen(s2) + 1;
	joined_str = malloc(size);
	if (joined_str == NULL)
		return (NULL);
	ft_strlcpy(joined_str, s1, size);
	ft_strlcat(joined_str, s2, size);
	return (joined_str);
}

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	dst_len;
	size_t	i;
	size_t	answer;

	i = 0;
	answer = ft_strlen(src);
	if (size == 0)
		return (answer);
	dst_len = ft_strlen(dst);
	while (dst_len + i + 1 < size && src[i] != '\0')
	{
		dst[dst_len + i] = src[i];
		i++;
	}
	dst[dst_len + i] = '\0';
	if (size < dst_len)
		answer += size;
	else
		answer += dst_len;
	return (answer);
}

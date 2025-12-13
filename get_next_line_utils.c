/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akinari <akinari@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 15:08:50 by aktsuji           #+#    #+#             */
/*   Updated: 2025/12/13 16:22:48 by akinari          ###   ########.fr       */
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

char	*ft_strjoin(char *s1, char const *s2)
{
	size_t	size;
	char	*joined_str;

	size = ft_strlen(s2) + 1;
    if (s1 != NULL)
        size += ft_strlen(s1);
	joined_str = malloc(size);
	if (joined_str == NULL)
        return safe_free(&s1);
    if (s1 != NULL)
	    ft_strlcpy(joined_str, s1, size);
	ft_strlcat(joined_str, s2, size);
    safe_free(&s1);
	return (joined_str);
}

int contain_new_line(char *str)
{
    int i;

    i = 0;
    while (str[i] != '\0')
    {
        if (str[i] == '\n')
            return true;
        i++;
    }
    return false;
}






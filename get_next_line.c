/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aktsuji <aktsuji@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 14:31:27 by akinari           #+#    #+#             */
/*   Updated: 2025/12/13 16:46:53 by aktsuji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stddef.h>

void	*safe_free(char **memory)
{
	if (!(*memory))
		return (NULL);
	free(*memory);
	*memory = NULL;
	return (NULL);
}

int	read_into_stash(int fd, char **stash, char *buf)
{
	ssize_t	read_size;

	while (true)
	{
		if (*stash && contain_new_line(*stash))
			return (safe_free(&buf) == NULL);
		read_size = read(fd, buf, BUFFER_SIZE);
		if (read_size < 0)
		{
			free(buf);
			return (safe_free(stash) != NULL);
		}
		if (read_size == 0)
		{
			free(buf);
			return (1);
		}
		buf[read_size] = '\0';
		*stash = ft_strjoin(*stash, buf);
		if (*stash == NULL)
			return (safe_free(&buf) != NULL);
	}
}

char	*extract_line(char *stash)
{
	size_t	size;
	char	*line;

	if (!stash)
		return (NULL);
	size = 0;
	while (stash[size] && stash[size] != '\n')
		size++;
	if (stash[size] == '\n')
		size++;
	if (size == 0)
		return (NULL);
	line = malloc(size + 1);
	if (!line)
		return (NULL);
	ft_strlcpy(line, stash, size + 1);
	return (line);
}

char	*shift_stash(char *stash)
{
	size_t	head;
	size_t	new_size;
	char	*new_stash;

	if (!stash)
		return (NULL);
	head = 0;
	while (stash[head] && stash[head] != '\n')
		head++;
	if (stash[head] == '\n')
		head++;
	new_size = ft_strlen(stash) - head;
	if (new_size == 0)
		return (safe_free(&stash));
	new_stash = malloc(new_size + 1);
	if (!new_stash)
		return (safe_free(&stash));
	ft_strlcpy(new_stash, stash + head, new_size + 1);
	safe_free(&stash);
	return (new_stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buf;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (safe_free(&stash));
	if (!read_into_stash(fd, &stash, buf))
		return (NULL);
	line = extract_line(stash);
	if (!line)
		return (safe_free(&stash));
	stash = shift_stash(stash);
	return (line);
}

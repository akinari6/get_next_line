/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aktsuji <aktsuji@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 14:41:00 by aktsuji           #+#    #+#             */
/*   Updated: 2025/11/21 18:26:36 by aktsuji          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static bool	contains_newline(const char *str)
{
	int	i;

	if (str == NULL)
		return (false);
	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '\n')
			return (true);
		i++;
	}
	return (false);
}

static char	*join(char *backup, char *buffer)
{
	char	*joined;

	if (backup == NULL)
		joined = ft_strjoin("", buffer);
	else
		joined = ft_strjoin(backup, buffer);
	free(backup);
	if (joined == NULL)
		return (NULL);
	return (joined);
}

static char	*extract_line(char **backup, char *buffer)
{
	size_t	length;
	char	*line;

	free(buffer);
	if (*backup == NULL || ft_strlen(*backup) == 0)
		return (free_buf(backup));
	length = 0;
	while ((*backup)[length] != '\0')
	{
		if ((*backup)[length] == '\n')
		{
			length++;
			break ;
		}
		length++;
	}
	line = malloc(length + 1);
	if (line == NULL)
		return (NULL);
	ft_strlcpy(line, *backup, length + 1);
	return (line);
}

static char	*trim(char *backup, char **next_line)
{
	size_t	length;
	size_t	res_size;
	char	*res;

	length = 0;
	while (backup[length] != '\0')
	{
		if (backup[length] == '\n')
		{
			length++;
			break ;
		}
		length++;
	}
	res_size = ft_strlen(backup) - length + 1;
	res = malloc(res_size);
	if (res == NULL)
	{
		free(backup);
		*next_line = NULL;
		return (NULL);
	}
	ft_strlcpy(res, backup + length, res_size);
	free(backup);
	return (res);
}

char	*get_next_line(int fd)
{
	static char	*backup = NULL;
	char		*buffer;
	char		*next_line;
	int			read_size;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (free_buf(&backup));
	while (!contains_newline(backup))
	{
		read_size = read(fd, buffer, BUFFER_SIZE);
		if (read_size <= 0)
			break ;
		buffer[read_size] = '\0';
		backup = join(backup, buffer);
		if (backup == NULL)
			return (free_buf(&buffer));
	}
	next_line = extract_line(&backup, buffer);
	if (next_line == NULL)
		return (free_buf(&backup));
	backup = trim(backup, &next_line);
	return (next_line);
}

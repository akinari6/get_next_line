/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aktsuji <aktsuji@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/21 14:41:00 by aktsuji           #+#    #+#             */
/*   Updated: 2025/11/21 17:12:04 by aktsuji          ###   ########.fr       */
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

// #include <stdio.h>

// void test_contains_newline(char *str)
// {
// 	bool result = contains_newline(str);
// 	if (result)
// 		printf("contain new line\n");
// 	else
// 		printf("doesn't contain new line\n");
// }

// int main()
// {
// 	test_contains_newline(NULL);
// 	test_contains_newline("");
// 	test_contains_newline("abcd\n");
// 	test_contains_newline("aaaaaa");
// }

static char	*join(char *backup, char *buffer)
{
	char	*joined;

	if (backup == NULL)
		joined = ft_strjoin("", buffer);
	else
		joined = ft_strjoin(backup, buffer);
	if (joined == NULL)
		return (NULL);
	free(backup);
	return (joined);
}

// #include <stdio.h>
// #include <string.h>

// void test_join(char *backup, char *buffer)
// {
// 	char *b;
// 	if (backup != NULL)
// 		b = strdup(backup);
// 	else
// 		b = NULL;
// 	char *joined = join(b, buffer);
// 	printf("|%s|\n", joined);
// }

// int main()
// {
// 	test_join("abcd", "1234");
// 	test_join(NULL, "1234");
// 	test_join("", "1234");
// 	test_join("abcd", "");
// 	test_join("", "");
// }

static char	*extract_line(char *backup)
{
	size_t	length;
	char	*line;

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
	line = malloc(length + 1);
	ft_strlcpy(line, backup, length + 1);
	return (line);
}

// #include <stdio.h>
// void test_extract_line(char *backup)
// {
// 	char *line = extract_line(backup);
// 	printf("%s", line);
// 	free(line);
// }

// int main()
// {
// 	test_extract_line("");
// 	test_extract_line("abcd");
// 	test_extract_line("abcd\n1234\n");
// }

static char	*trim(char *backup)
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
		return (NULL);
	ft_strlcpy(res, backup + length, res_size);
	free(backup);
	return (res);
}

// #include <stdio.h>
// #include <string.h>

// void test_trim(char *backup)
// {
// 	char *b = strdup(backup);
// 	b = trim(b);
// 	printf("|%s|\n", b);
// 	free(b);
// }

// int main()
// {
// 	test_trim("");
// 	test_trim("abcd");
// 	test_trim("abcd\naaa\n123\nmmmm");
// }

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
		return NULL;
	while (!contains_newline(backup))
	{
		read_size = read(fd, buffer, BUFFER_SIZE);
		if (read_size <= 0)
			break ;
		buffer[read_size] = '\0';
		backup = join(backup, buffer);
	}
	free(buffer);
	if (backup == NULL || ft_strlen(backup) == 0)
	{
		free(backup);
		return NULL;
	}
	next_line = extract_line(backup);
	backup = trim(backup);
	return (next_line);
}

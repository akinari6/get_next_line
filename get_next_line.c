/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aktsuji <aktsuji@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/07 14:31:27 by akinari           #+#    #+#             */
/*   Updated: 2025/12/13 16:45:25 by aktsuji          ###   ########.fr       */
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

// fdから改行または終端まで読み込みを繰り返す
// 読み込んだ文字列を　stashに結合する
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

#include <fcntl.h>
#include <stdio.h>
#include <string.h>

void	print_test(char *file, char *init)
{
	int		fd;
	char	*stash;
	char	*buf;

	fd = open(file, O_RDONLY);
	stash = init == NULL ? NULL : strdup(init);
	buf = malloc(BUFFER_SIZE + 1);
	printf("(%s, %s)\n", file, init);
	printf("before: %s\n", stash);
	read_into_stash(fd, &stash, buf);
	printf("after: %s\n\n", stash);
}

// int main()
// {
//     // 空のファイル
//     print_test("blank", NULL);
//     print_test("blank", "++++");
//     print_test("blank", "++++\n");

//     // 改行を含まないファイル
//     print_test("no_new_line", NULL);
//     print_test("no_new_line", "++++");
//     print_test("no_new_line", "++++\n");

//     // 改行を含むファイル
//     print_test("contain_new_line", NULL);
//     print_test("contain_new_line", "++++");
//     print_test("contain_new_line", "++++\n");

//     // 改行で終了するファイル
//     print_test("end_with_new_line", NULL);
//     print_test("end_with_new_line", "++++");
//     print_test("end_with_new_line", "++++\n");
// }

// stashを読み込み改行までを複製して返す
// 改行が存在しない場合は全てを複製して返す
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

// test extract line
// #include <stdio.h>
// int main()
// {
//     // NULL
//     char *ac1 = extract_line(NULL);
//     printf("ac1: %p\n", ac1);

//     // blank
//     char *ac2 = extract_line("");
//     printf("ac2: %p\n", ac2);

//     // contain new line
//     char *ac3 = extract_line("abcd\n1234");
//     printf("ac3: %s\n", ac3);

//     // no new line
//     char *ac4 = extract_line("abcde");
//     printf("ac4: %s\n", ac4);
// }

// stashを読み込み始めの改行までを取り除く
// 改行が存在しない場合は全てを取り除く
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

// #include <stdio.h>
// #include <string.h>
// int main()
// {
//     // NULL
//     char *ac1 = shift_stash(NULL);
//     printf("ac1: %p\n", ac1);

//     // ""
//     char *stash2 = strdup("");
//     char *ac2 = shift_stash(stash2);
//     printf("ac2: %p\n", ac2);

//     // contain new line
//     char *stash3 = strdup("abcde\n1234\n");
//     char *ac3 = shift_stash(stash3);
//     printf("ac3: %s\n", ac3);

//     // no new line
//     char *stash4 = strdup("abcd");
//     char *ac4 = shift_stash(stash4);
//     printf("ac4: %p\n", ac4);

//     char *stash5 = strdup("\n");
//     char *ac5 = shift_stash(stash4);
//     printf("ac5: %p\n", ac5);
// }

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
	if (!read_into_stash(fd, &stash, buf)) // 失敗時はstashをfree。常にbufのfreeを内部で行う　
		return (NULL);
	line = extract_line(stash);
	if (!line)
		return (safe_free(&stash));
	stash = shift_stash(stash);
	return line;
}

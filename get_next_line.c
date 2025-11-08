/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akinari <akinari@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 21:00:21 by akinari           #+#    #+#             */
/*   Updated: 2025/11/08 23:32:55 by akinari          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char *stash_append(char *s1, const char *s2)
{
    
}

char *consume_line(char *stash)
{
    
}

char *get_next_line(int fid)
{
    static char *stash[FD_MAX];
    char buffer[BUFFER_SIZE + 1];
    size_t bytes_read;
    char *line_to_return;

    if (BUFFER_SIZE <= 0 || fid < 0 || fid >= FD_MAX)
        return NULL;
    while (true)
    {
        bytes_read = read(fid, buffer, BUFFER_SIZE);
        if (bytes_read <= 0)
            break;
        buffer[bytes_read] = '\0';
        stash[fid] = stash_append(stash[fid], buffer); // stashとbufferを結合する。stashがNULLの場合はbufferをコピーして返す。元々のstash[fid]もfreeする。
        if (ft_strchr(stash[fid], '\n') != NULL)
            break;
    }
    line_to_return = extract_line(stash[fid]); // stashから改行までを取り出す。改行がない場合は残り全部。改行も文字もない場合（updateでNULLになるはず）はNULLを返す
    stash[fid] = consume_line(stash[fid]); // stashから改行までを削除する。改行がない場合は残り全てを削除し、NULLを代入する。
    return line_to_return;
}
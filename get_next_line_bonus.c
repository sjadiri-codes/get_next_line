/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sojadiri <sojadiri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:49:03 by sojadiri          #+#    #+#             */
/*   Updated: 2026/11/22 21:25:20 by sojadiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*buffer_allocation(void)
{
	char	*buffer;

	buffer = malloc(BUFFER_SIZE);
	return (buffer);
}

char	*get_next_line(int fd)
{
	static t_track	st[1024];
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	if (!st[fd].buffer)
		st[fd].buffer = buffer_allocation();
	line = NULL;
	while (1)
	{
		if (st[fd].pos >= st[fd].bytes_read)
			st[fd].buff_has_newline = 0;
		if (!st[fd].buff_has_newline)
		{
			st[fd].bytes_read = read(fd, st[fd].buffer, BUFFER_SIZE);
			if (st[fd].bytes_read <= 0)
				break ;
			st[fd].pos = 0;
		}
		line = append_to_line(line, &st[fd]);
		if (st[fd].buff_has_newline || !line)
			break ;
	}
	free(st[fd].buffer);
	return (line);
}

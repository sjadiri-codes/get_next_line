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

static void	free_buffer(char **buffer)
{
	free((*buffer));
	*buffer = NULL;
}

static void	buffer_allocation(char	**buffer)
{
	if (!*buffer)
		*buffer = malloc(BUFFER_SIZE);
}

static char	*check_line(t_track *st, char *line)
{
	if (!line)
	{
		free_buffer(&(st->buffer));
		return (NULL);
	}
	return (line);
}

static char	*check_read(t_track *st, char *line)
{
	free_buffer(&(st->buffer));
	st->pos = 0;
	st->buff_has_newline = 0;
	if (st->bytes_read == 0)
		return (line);
	st->bytes_read = 0;
	free(line);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static t_track	st[1024];
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	buffer_allocation(&(st[fd].buffer));
	if (!st[fd].buffer)
		return (NULL);
	line = NULL;
	while (1)
	{
		if (st[fd].pos >= st[fd].bytes_read)
			st[fd].buff_has_newline = 0;
		if (!st[fd].buff_has_newline)
		{
			st[fd].bytes_read = read(fd, st[fd].buffer, BUFFER_SIZE);
			if (st[fd].bytes_read <= 0)
				return (check_read(&st[fd], line));
			st[fd].pos = 0;
		}
		line = append_to_line(line, &st[fd]);
		if (st[fd].buff_has_newline || !line)
			return (check_line(&st[fd], line));
	}
	return (line);
}

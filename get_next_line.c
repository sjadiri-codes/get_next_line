/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sojadiri <sojadiri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 17:16:15 by sojadiri          #+#    #+#             */
/*   Updated: 2026/11/11 17:16:16 by sojadiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*check_read(t_track *st, char *line)
{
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
	static t_track	st;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	while (1)
	{
		if (st.pos >= st.bytes_read)
			st.buff_has_newline = 0;
		if (!st.buff_has_newline)
		{
			st.bytes_read = read(fd, st.buffer, BUFFER_SIZE);
			if (st.bytes_read <= 0)
				return (check_read(&st, line));
			st.pos = 0;
		}
		line = append_to_line(line, &st);
		if (st.buff_has_newline || !line)
			break ;
	}
	return (line);
}

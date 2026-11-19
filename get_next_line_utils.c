/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sojadiri <sojadiri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 17:16:09 by sojadiri          #+#    #+#             */
/*   Updated: 2026/11/11 17:16:10 by sojadiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	check_new_line(t_track st)
{
	ssize_t	i;

	i = st.pos;
	while (i < st.bytes_read)
	{
		if (st.buffer[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

size_t	ft_strlen(const char *str)
{
	size_t	len;

	len = 0;
	while (str[len])
		len++;
	return (len);
}

ssize_t	get_len_until_newline(t_track st)
{
	ssize_t	i;
	ssize_t	len;

	i = st.pos;
	len = 0;
	while (i < st.bytes_read && st.buffer[i] != '\n')
	{
		i++;
		len++;
	}
	if (i != st.bytes_read && st.buffer[i] == '\n')
		len++;
	return (len);
}

char	*strjoin(char *new, char *line, t_track *st)
{
	ssize_t	i;
	ssize_t	j;

	i = st->pos;
	j = 0;
	if (line)
	{
		while (line[j])
		{
			new[j] = line[j];
			j++;
		}
		free(line);
	}
	while (i < st->bytes_read && st->buffer[i] != '\n')
		new[j++] = st->buffer[i++];
	if (i != st->bytes_read && st->buffer[i++] == '\n')
		new[j++] = '\n';
	new[j] = '\0';
	st->pos = i;
	return (new);
}

char	*append_to_line(char *line, t_track *st)
{
	ssize_t		len_line;
	ssize_t		len_append;
	char		*new;

	if (!line)
		len_line = 0;
	else
		len_line = ft_strlen(line);
	len_append = get_len_until_newline(*st);
	new = malloc(len_line + len_append + 1);
	if (!new)
	{
		if (line)
			free(line);
		return (NULL);
	}
	return (strjoin(new, line, st));
}

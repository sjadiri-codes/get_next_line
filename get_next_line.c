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

int	check_new_line(char *buff, int pos, ssize_t n)
{
	ssize_t	i;

	i = pos;
	while (i < n)
	{
		if (buff[i] == '\n')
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

ssize_t	get_len_until_newline(char *buff, ssize_t n, int pos)
{
	ssize_t	i;
	ssize_t	len;

	i = pos;
	len = 0;
	while (i < n && buff[i] != '\n')
	{
		i++;
		len++;
	}
	if (i != n && buff[i] == '\n')
		len++;
	return (len);
}

/*char	*strjoin(char *line, char *buff, size_t total_len, ssize_t n)
{
	size_t	i;
	size_t	j;
}*/

char	*append_to_line(char *line, char *buff, int *pos, ssize_t n)
{
	ssize_t		i;
	ssize_t		j;
	ssize_t		len_line;
	ssize_t		len_append;
	char		*new;

	if (!line)
		len_line = 0;
	else
		len_line = ft_strlen(line);
	len_append = get_len_until_newline(buff, n, *pos);
	if (len_append == 0)
		return (NULL);
	new = malloc(len_line + len_append + 1);
	if (!new)
	{
		if (line)
			free(line);
		return (NULL);
	}
	i = *pos;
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
	while (i < n && buff[i] != '\n')
		new[j++] = buff[i++];
	if (i != n && buff[i++] == '\n')
		new[j++] = '\n';
	new[j] = '\0';
	*pos = i;
	return (new);
}

// "hello world"
char	*get_next_line(int fd)
{
	static t_track	st;
	char			*line;
	ssize_t			bytes_read;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	while (1)
	{
		if (!st.buff_has_newline)
		{
			bytes_read = read(fd, st.buffer, BUFFER_SIZE);
			if (bytes_read <= 0)
				return (line);
			st.pos = 0;
		}
		st.buff_has_newline = check_new_line(st.buffer, st.pos, bytes_read);
		line = append_to_line(line, st.buffer, &st.pos, bytes_read);
		if (st.buff_has_newline || !line)
			break ;
	}
	return (line);
}

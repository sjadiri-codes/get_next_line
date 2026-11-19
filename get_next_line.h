/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sojadiri <sojadiri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 17:16:19 by sojadiri          #+#    #+#             */
/*   Updated: 2026/11/11 17:18:53 by sojadiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1337
# endif

# include <stdlib.h>
# include <unistd.h>

typedef struct s_track
{
	char	buffer[BUFFER_SIZE];
	ssize_t	pos;
	int		buff_has_newline;
	ssize_t	bytes_read;
}	t_track;

int		check_new_line(t_track st);
size_t	ft_strlen(const char *str);
ssize_t	get_len_until_newline(t_track st);
char	*strjoin(char *new, char *line, t_track *st);
char	*append_to_line(char *line, t_track *st);
char	*get_next_line(int fd);

#endif

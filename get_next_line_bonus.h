/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sojadiri <sojadiri@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 10:49:09 by sojadiri          #+#    #+#             */
/*   Updated: 2026/11/20 10:49:10 by sojadiri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# define MAX_FD 1024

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

size_t	ft_strlen(const char *str);
ssize_t	get_len_until_newline(t_track *st);
char	*strjoin(char *new, char *line, t_track *st);
char	*append_to_line(char *line, t_track *st);
char	*get_next_line(int fd);

#endif

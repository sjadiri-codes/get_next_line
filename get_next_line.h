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

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 1337
#endif

# include <stdlib.h>
# include <unistd.h>

typedef struct	s_track
{
	char	buffer[BUFFER_SIZE];
	int		pos;
	int		buff_has_newline;
}	t_track;

char	*get_next_line(int fd);

#endif

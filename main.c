#include <stdio.h>
#include <fcntl.h>
#include "get_next_line.h"


int main()
{
	char	*line;
	int		fd1;

	//int fd = open("foo.txt", O_CREAT | O_RDONLY);
	//int ret = write(fd, "hello", 5);
	//printf("%d\n", ret);


	//fd1 = open("big_line_no_nl.txt", O_RDONLY);
	fd1 = open("large_file.txt", O_RDONLY);
	while (1)
	{
		line = get_next_line(fd1);
		if (line)
		{
			printf("%s", line);
			free(line);
		}
		else
			break;
	}

	close(fd1);
	return (0);
}
/*
char	*get_next_line(int fd)
{
	static t_track	st;

	if (fd < 0)
		return (NULL);
	char	*line = NULL;
	int		len_line = 0;

	if (st.n == 0)
		st.n = read(fd, st.buffer, BUFFER_SIZE);

	printf("%d\n", st.n);

	int tmp = st.pos;
	while (tmp < st.n)
	{
		len_line++;
		if (st.buffer[tmp] == '\n')
		{	
			line = ft_substr(st.buffer, st.pos, len_line);
			st.pos = tmp + 1;
			break;
		}
		if (tmp == st.n)
		{
			line = ft_substr(st.buffer, st.pos, len_line);
			break;
		}
		tmp++;
	}
	return (line);
}*/


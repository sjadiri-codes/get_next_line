#include <stdio.h>
#include <fcntl.h>
// #include "get_next_line.h"
#include "get_next_line_bonus.h"


int main()
{
	char	*line;
	int		fd1;
	int		fd2;

	//int fd = open("foo.txt", O_CREAT | O_RDONLY);
	//int ret = write(fd, "hello", 5);
	//printf("%d\n", ret);



	/*
	int fd_dup;
	fd1 = open("file.txt", O_RDONLY);

	int i = 0;
	while (i < 1024)
	{
		fd_dup = dup(fd1);
		printf("%d\n", fd_dup);
		i++;
		if (fd_dup == -1)
			printf("fail\n");
	}*/


	/*
	int fd =  open("file.txt", O_RDONLY);
	
	int ret = read(fd, NULL, 10);

	printf("%d\n", ret);*/

	fd1 = open("file.txt", O_RDONLY);
	while (1)
	{
		line = get_next_line(fd1);
		if (line)
		{
			printf("%s", line);
			free(line);
		}
		if (!line)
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


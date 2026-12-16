/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mquaibl <mquaibl@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-11-27 09:01:12 by mquaibl           #+#    #+#             */
/*   Updated: 2026-11-27 09:01:12 by mquaibl          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	char		*tail;

	line = NULL;
	tail = NULL;
	if (SEPARATOR && fill_stash(fd, &stash))
		line = extract_line(stash);
	if (line && stash[text_len(line)])
	{
		if (!append_text(&tail, stash + text_len(line)))
		{
			free(line);
			line = NULL;
		}
	}
	free(stash);
	stash = tail;
	return (line);
}

/* #include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>

int	main(void)
{
	char	*line;
	int		fd;

	fd = open("text.txt", O_RDONLY);
	if (fd < 0)
		return (1);

	line = get_next_line(fd);
	while (line)
	{
		printf("[%s]\n", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
 */

/*  #include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

int main(void)
{
    char    *line;
    int     fd;

    fd = open("text.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    line = get_next_line(fd, ';');
    while (line)
    {
        printf("[%s]\n", line);
        free(line);
        line = get_next_line(fd, ';');
    }
    close(fd);
    return (0);
} */
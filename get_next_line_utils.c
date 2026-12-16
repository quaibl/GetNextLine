/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mquaibl <mquaibl@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-14 14:57:56 by mquaibl           #+#    #+#             */
/*   Updated: 2026-12-14 14:57:56 by mquaibl          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	text_len(const char *s)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i])
		i++;
	return (i);
}

const char	*find_separator(const char *s)
{
	if (!s)
		return (NULL);
	while (*s && *s != SEPARATOR)
		s++;
	if (*s == SEPARATOR)
		return (s);
	return (NULL);
}

int	append_text(char **stash, const char *src)
{
	char	*tmp;
	size_t	a;
	size_t	b;
	size_t	i;

	a = text_len(*stash);
	b = text_len(src);
	if (b == (size_t)-1 || a > (size_t)-1 - b - 1)
		return (0);
	tmp = malloc(a + b + 1);
	if (!tmp)
		return (0);
	i = 0;
	while (i < a + b)
	{
		if (i < a)
			tmp[i] = (*stash)[i];
		else
			tmp[i] = src[i - a];
		i++;
	}
	tmp[i] = '\0';
	free(*stash);
	*stash = tmp;
	return (1);
}

int	fill_stash(int fd, char **stash)
{
	char	*buf;
	char	probe;
	ssize_t	n;
	size_t	size;

	size = (size_t)BUFFER_SIZE;
	if (fd < 0 || BUFFER_SIZE <= 0 || size == (size_t)-1)
		return (0);
	if (find_separator(*stash))
		return (read(fd, &probe, 0) >= 0);
	buf = malloc(size + 1);
	if (!buf)
		return (0);
	buf[0] = '\0';
	n = 1;
	while (n > 0 && !find_separator(buf))
	{
		n = read(fd, buf, size);
		if (n > 0)
			buf[n] = '\0';
		if (n > 0 && !append_text(stash, buf))
			n = -1;
	}
	free(buf);
	return (n >= 0);
}

char	*extract_line(const char *stash)
{
	char		*line;
	const char	*nl;
	size_t		len;
	size_t		i;

	if (!stash || !*stash)
		return (NULL);
	nl = find_separator(stash);
	if (nl)
		len = (size_t)(nl - stash) + 1;
	else
		len = text_len(stash);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

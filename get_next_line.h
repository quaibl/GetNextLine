/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mquaibl <mquaibl@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-14 14:58:11 by mquaibl           #+#    #+#             */
/*   Updated: 2026-12-14 14:58:11 by mquaibl          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# ifndef SEPARATOR
#  define SEPARATOR '\n'
# endif

char		*get_next_line(int fd);
size_t		text_len(const char *s);
const char	*find_separator(const char *s);
int			append_text(char **stash, const char *src);
int			fill_stash(int fd, char **stash);
char		*extract_line(const char *stash);
#endif

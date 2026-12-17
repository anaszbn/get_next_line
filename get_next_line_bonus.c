/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anzabane <anzabane@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 13:24:26 by anzabane          #+#    #+#             */
/*   Updated: 2026/11/26 13:50:47 by anzabane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strdup(char *s)
{
	size_t	i;
	char	*new;

	i = 0;
	new = malloc(ft_strlen(s) + 1);
	if (!new)
		return (NULL);
	while (s[i])
	{
		new[i] = s[i];
		i++;
	}
	new[i] = '\0';
	return (new);
}

static char	*read_svd(int fd, char *svd)
{
	char		*buffer;
	char		*joined;
	ssize_t		byt_read;

	buffer = malloc((size_t)(BUFFER_SIZE + 1));
	if (!buffer)
		return (free(svd), NULL);
	while (!ft_strchr(svd, '\n'))
	{
		byt_read = read(fd, buffer, BUFFER_SIZE);
		if (byt_read < 0)
			return (free(svd), free(buffer), NULL);
		if (byt_read == 0)
			break ;
		buffer[byt_read] = '\0';
		joined = ft_strjoin(svd, buffer);
		free(svd);
		if (!joined)
			return (free(buffer), NULL);
		svd = joined;
	}
	free(buffer);
	return (svd);
}

static char	*cut_line(char **sv)
{
	char	*nl;
	char	*line;
	char	*rest;
	size_t	len;

	nl = ft_strchr(*sv, '\n');
	if (nl)
		len = nl - *sv + 1;
	else
		len = ft_strlen(*sv);
	line = ft_substr(*sv, 0, len);
	rest = ft_substr(*sv, len, ft_strlen(*sv) - len);
	if (!line || !rest)
		return (free(line), free(*sv), free(rest), *sv = NULL, NULL);
	free(*sv);
	if (!*rest)
	{
		free(rest);
		*sv = NULL;
	}
	else
		*sv = rest;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*svd[MAX_FD];

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= MAX_FD)
		return (NULL);
	if (!svd[fd])
	{
		svd[fd] = ft_strdup("");
		if (!svd[fd])
			return (NULL);
	}
	svd[fd] = read_svd(fd, svd[fd]);
	if (!svd[fd] || !*svd[fd])
		return (free(svd[fd]), svd[fd] = NULL, NULL);
	return (cut_line(&svd[fd]));
}

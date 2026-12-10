/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarouf <smarouf@learner.42.tech>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:29:18 by smarouf           #+#    #+#             */
/*   Updated: 2026/12/05 14:29:21 by smarouf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_abort_read(char *buffer, char *save)
{
	free(buffer);
	if (save)
		free(save);
	return (NULL);
}

static char	*ft_read_file(int fd, char *save)
{
	char	*buffer;
	ssize_t	nb_lu;

	buffer = malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
	if (!buffer)
		return (ft_abort_read(NULL, save));
	nb_lu = 1;
	while (nb_lu > 0 && !ft_strchr(save, '\n'))
	{
		nb_lu = read(fd, buffer, (size_t)BUFFER_SIZE);
		if (nb_lu < 0)
			return (ft_abort_read(buffer, save));
		buffer[nb_lu] = '\0';
		save = ft_strjoin_free(save, buffer);
		if (!save)
			return (ft_abort_read(buffer, NULL));
	}
	free(buffer);
	return (save);
}

static char	*ft_extract_line(char *save)
{
	char	*line;
	size_t	len;
	size_t	i;

	if (!save || !save[0])
		return (NULL);
	len = 0;
	while (save[len] && save[len] != '\n')
		len++;
	if (save[len] == '\n')
		len++;
	line = malloc(sizeof(char) * (len + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = save[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*ft_update_save(char *save)
{
	char	*new_save;
	char	*newline;

	newline = ft_strchr(save, '\n');
	if (!newline || !*(newline + 1))
	{
		free(save);
		return (NULL);
	}
	new_save = ft_strdup(newline + 1);
	free(save);
	return (new_save);
}

char	*get_next_line(int fd)
{
	static char	*save;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	save = ft_read_file(fd, save);
	if (!save)
		return (NULL);
	line = ft_extract_line(save);
	save = ft_update_save(save);
	return (line);
}

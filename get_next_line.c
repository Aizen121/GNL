/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amaazouz <amaazouz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 12:31:19 by amaazouz          #+#    #+#             */
/*   Updated: 2025/11/20 20:32:28 by amaazouz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

char	*set_line(char **tmp)
{
	size_t	len;
	size_t	len2;
	char	*line;

	line = NULL;
	len2 = ft_strlen(*tmp);
	len = len2 - ft_strlen(ft_strchr(*tmp, '\n')) + 1;
	line = ft_substr(*tmp, 0, len, 0);
	if (!line)
		return (free(tmp), NULL);
	*tmp = ft_substr(*tmp, len, len2, 1);
	if (!*tmp)
		return (free(*tmp), free(line), NULL);
	if (*tmp[0] == '\0')
	{
		free(*tmp);
		*tmp = NULL;
	}
	return (line);
}

char	*ft_fill(char *buff, char *tmp)
{
	char	*keeptmp;

	keeptmp = NULL;
	keeptmp = ft_strdup(tmp);
	free(tmp);
	tmp = ft_strjoin(keeptmp, buff);
	if (!tmp)
		return (free(tmp), NULL);
	free(keeptmp);
	free(buff);
	return (tmp);
}

char	*get_next_line(int fd)
{
	ssize_t			rd;
	char			*buff;
	static char		*tmp;
	char			*line;

	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	rd = 1;
	while (rd != 0 && line == NULL)
	{
		if (ft_strchr(tmp, '\n') != NULL)
			return (set_line(&tmp));
		buff = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
		if (!buff)
			return (NULL);
		rd = read (fd, buff, BUFFER_SIZE);
		buff[rd] = 0;
		if (rd <= 0)
			break ;
		tmp = ft_fill(buff, tmp);
		buff = NULL;
	}
	free(buff);
	return (line);
}

int	main(void)
{
	int		fd;
	char	*str;

	str = NULL;
	fd = open ("text.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("erreur\n");
		return (1);
	}
	str = get_next_line(fd);
	while (str != NULL)
	{
		printf("%s", str);
		free(str);
		str = get_next_line(fd);
	}
	free(str);
	return (0);
}

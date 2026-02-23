/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jose-daf <jose-daf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 15:14:28 by jose-daf          #+#    #+#             */
/*   Updated: 2025/07/15 17:29:38 by jose-daf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_read_allocate_free(char *save)
{
	int		i;
	int		n;
	char	*new_save;

	i = 0;
	while (save[i] != '\0' && save[i] != '\n')
		i++;
	if (save[i] == '\0')
	{
		free(save);
		return (NULL);
	}
	new_save = ft_calloc_bzero(sizeof(char), (ft_strlen(save) - i + 1));
	i++;
	n = 0;
	while (save[i] != '\0')
		new_save[n++] = save[i++];
	free(save);
	return (new_save);
}

char	*make_line_from(char *save)
{
	int		i;
	char	*line;

	i = 0;
	if (save[i] == '\0')
		return (NULL);
	while (save[i] != '\0' && save[i] != '\n')
		i++;
	if (save[i] == '\n')
		i++;
	line = ft_calloc_bzero(sizeof(char), (i + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (save[i] != '\0' && save[i] != '\n')
	{
		line[i] = save[i];
		i++;
	}
	if (save[i] == '\n')
		line[i] = '\n';
	return (line);
}

char	*read_until_next_line(int fd, char *save)
{
	int		n_chars;
	char	*tmp;

	if (!save)
		save = ft_calloc_bzero(1, 1);
	tmp = ft_calloc_bzero(sizeof(char), BUFFER_SIZE + 1);
	n_chars = 1;
	while (n_chars > 0)
	{
		n_chars = read(fd, tmp, BUFFER_SIZE);
		if (n_chars == -1)
		{
			free(tmp);
			free(save);
			return (NULL);
		}
		tmp[n_chars] = '\0';
		save = ft_strjoin_gnl(save, tmp, 1);
		if (ft_strchr(save, '\n'))
			break ;
	}
	free(tmp);
	return (save);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	*save;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	save = read_until_next_line(fd, save);
	if (save == NULL)
		return (NULL);
	line = make_line_from(save);
	save = ft_read_allocate_free(save);
	return (line);
}

/* int	main(void)
{
	int	fd = open("file.txt", O_RDONLY);
	char	*line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
} */

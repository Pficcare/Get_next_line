/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pficcare <pficcare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 15:12:01 by pficcare          #+#    #+#             */
/*   Updated: 2026/05/12 12:51:37 by pficcare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_save(char *txt)
{
	char	*save;
	int		i;
	int		len;

	i = 0;
	if (!txt || !txt[i])
		return (free(txt), NULL);
	while (txt[i] && txt[i] != '\n')
		i++;
	if (txt[i] == '\n')
		i++;
	len = 0;
	while (txt[i + len])
		len++;
	save = malloc(sizeof(char) * (len + 1));
	if (!save)
		return (free(txt), NULL);
	len = 0;
	while (txt[i])
		save[len++] = txt[i++];
	save[len] = '\0';
	return (free(txt), save);
}

static char	*ft_line(char *txt)
{
	size_t	len;
	size_t	i;
	char	*line;

	if (txt == NULL || !txt[0])
		return (NULL);
	len = 0;
	while (txt[len] && txt[len] != '\n')
		len++;
	if (txt[len] == '\n')
		len++;
	line = malloc(sizeof(char) * (len + 1));
	if (!line)
		return (free(txt), NULL);
	i = 0;
	while (i < len)
	{
		line[i] = txt[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*ft_freejoin(char *txt, char *buff)
{
	char	*m_txt;
	size_t	len;

	len = 0;
	if (txt == NULL)
	{
		len = ft_strlen(buff);
		m_txt = malloc(sizeof(char) * (len + 1));
		if (!m_txt)
			return (free(txt), NULL);
		ft_strcpy(m_txt, buff);
		return (m_txt);
	}
	len = ft_strlen(txt) + ft_strlen(buff);
	m_txt = malloc(sizeof(char) * (len + 1));
	if (!m_txt)
		return (free(txt), NULL);
	m_txt = ft_strlcat(m_txt, txt, buff);
	return (m_txt);
}

char	*get_next_line(int fd)
{
	static char	*txt;
	char		*line;
	static char	buff[BUFFER_SIZE + 1];
	ssize_t		r_rd;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	r_rd = 1;
	line = NULL;
	while (!ft_strchr(txt, '\n') && (r_rd > 0))
	{
		r_rd = read(fd, buff, BUFFER_SIZE);
		if (r_rd < 0)
			return (free(txt), txt = NULL, line = NULL, NULL);
		buff[r_rd] = '\0';
		txt = ft_freejoin(txt, buff);
	}
	if (ft_strchr(txt, '\n') || (r_rd == 0))
	{
		line = ft_line(txt);
		txt = ft_save(txt);
	}
	return (line);
}

/*int	main(void)
{
	char	*line;
	int		fd;

	fd = 0;
	line = NULL;
	fd = open("./text.txt", O_RDONLY);
	while ((line = get_next_line(fd)) != NULL)
	{
		write(1, line, ft_strlen(line));
		free(line);
	}
	close(fd);
	return (0);
}*/

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pficcare <pficcare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 15:11:47 by pficcare          #+#    #+#             */
/*   Updated: 2026/05/11 15:12:06 by pficcare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_strcpy(char *txt, char *buff)
{
	size_t	i;

	i = 0;
	while (buff[i])
	{
		txt[i] = buff[i];
		i++;
	}
	txt[i] = '\0';
}

int	ft_strlen(const char *txt)
{
	int	i;

	i = 0;
	if (txt == NULL)
		return (0);
	while (txt[i])
		i++;
	return (i);
}

int	ft_strchr(char *txt, char sep)
{
	if (txt == NULL)
		return (0);
	while (*txt && *txt != sep)
		txt++;
	if (*txt == sep)
		return (1);
	return (0);
}

char	*ft_strlcat(char *m_txt, char *txt, char *buff)
{
	int	i;
	int	j;

	i = 0;
	while (txt[i])
	{
		m_txt[i] = txt[i];
		i++;
	}
	j = 0;
	while (buff[j])
	{
		m_txt[i + j] = buff[j];
		j++;
	}
	m_txt[i + j] = '\0';
	free(txt);
	return (m_txt);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pficcare <pficcare@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/11 15:08:16 by pficcare          #+#    #+#             */
/*   Updated: 2026/05/11 15:55:51 by pficcare         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 5
# endif

# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

/*-----Functions definition-----*/

void	ft_strcpy(char *txt, char *buff);
int		ft_strlen(const char *txt);
int		ft_strchr(char *txt, char sep);
char	*ft_strlcat(char *m_txt, char *txt, char *buff);
char	*get_next_line(int fd);

#endif
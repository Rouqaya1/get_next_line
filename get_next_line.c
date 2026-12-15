/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiba <rsiba@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:27:44 by rsiba             #+#    #+#             */
/*   Updated: 2026/12/15 14:51:46 by rsiba            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"


char	*get_next_line(int fd)
{
	static char		*rest;
	char			*buf;
	int				nb_octet_lu;
	char			*temp;
	char			*line;
	static size_t	capacity;
	static size_t	len_rest;

	nb_octet_lu = 1;
	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, NULL, 0) < 0)
		return (NULL);
	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
		return (NULL);
	while (nb_octet_lu > 0)
	{
		if (verify_rest(rest, len_rest))
		{
			line = extract_line(rest, &len_rest);
			free(buf);
			return (line);
		}
		nb_octet_lu = read(fd, buf, BUFFER_SIZE);
		if (nb_octet_lu == -1)
		{
			free(rest);
			capacity = 0;
			len_rest = 0;
			free(buf);
			return (rest);
		}
		else if (nb_octet_lu == 0)
		{
			free(buf);
			if (rest && rest[0] != 0)
			{
				line = extract_line(rest, &len_rest);
				free(rest);
				capacity = 0;
				len_rest = 0;
				rest = NULL;
				return (line);
			}
			else
			{
				free(rest);
				rest = NULL;
				capacity = 0;
				len_rest = 0;
				return (rest);
			}
		}
		buf[nb_octet_lu] = '\0';
		temp = ft_join(rest, buf, &capacity, &len_rest);
		if (!temp)
		{
			rest = NULL;
    		capacity = 0;
			len_rest = 0;
    		free(buf);
			return (NULL);
		}
		rest = temp;
	}
    return (NULL);
}
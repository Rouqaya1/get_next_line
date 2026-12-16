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

static void	ft_free(char **rest, size_t *len_rest, char *buf)
{
	free(*rest);
	free(buf);
	*rest = NULL;
	*len_rest = 0;
}

static int	read_buffer(int fd, char *buf, char **rest, size_t *len_rest)
{
	int		nb_octet_lu;
	char	*temp;

	nb_octet_lu = read(fd, buf, BUFFER_SIZE);
	if (nb_octet_lu <= 0)
		return (nb_octet_lu);
	buf[nb_octet_lu] = '\0';
	temp = ft_join(*rest, buf, len_rest);
	if (!temp)
		return (-2);
	*rest = temp;
	return (nb_octet_lu);
}

static char	*fin_fichier(char *buf, char **rest, size_t *len_rest)
{
	char			*line;
	
	if (*rest && (*rest)[0] != 0)
	{
		line = extract_line(*rest, len_rest);
		ft_free(rest, len_rest, buf);
		return (line);
	}
	else
	{
		ft_free(rest, len_rest, buf);
		return (NULL);
	}
}

static void	*read_loop(char **rest, char *buf, size_t *len_rest, int fd)
{
	int				nb_octet_lu;

	nb_octet_lu = 1;
	while (nb_octet_lu > 0)
	{
		if (verify_rest(*rest, *len_rest))
		{
			free(buf);
			return (extract_line(*rest, len_rest));
		}
		nb_octet_lu = read_buffer(fd, buf, rest, len_rest);
		if (nb_octet_lu == -1)
		{
			ft_free(rest, len_rest, buf);
			return (NULL);
		}
		else if (nb_octet_lu == 0)
			return(fin_fichier(buf, rest, len_rest));
		else if (nb_octet_lu == -2)
			ft_free(rest, len_rest, buf);
	}
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char		*rest;
	char			*buf;
	static size_t	len_rest;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, NULL, 0) < 0)
		return (NULL);
	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
    	return (NULL);
    return (read_loop(&rest, buf, &len_rest, fd));
}
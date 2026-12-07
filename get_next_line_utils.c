/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiba <rsiba@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:13:50 by rsiba             #+#    #+#             */
/*   Updated: 2026/12/07 11:48:28 by rsiba            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#define BUFFER_SIZE 8
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>

size_t	ft_strlen(char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*extract_line(char *rest)
{
	char	*line;
	size_t	i;
	size_t	len_line;
	size_t	j;

	i = 0;
	while (rest[i] != '\n' && rest[i])
		i++;
	if (rest[i] == '\n')
		i++;
	len_line = i;
	line = malloc(sizeof(char) * (len_line + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (i < len_line)
	{
		line[i] = rest[i];
		i++;
	}
	line[i] = '\0';
	j = 0;
	while (rest[i])
		rest[j++] = rest[i++];
	rest[j] = '\0';
	return (line);
}

char	*ft_join(char *rest, char *buf)
{
	size_t	len_rest;
	size_t	len_buf;
	char	*new_rest;
	size_t	i;
	size_t	j;

	if (!buf)
		len_buf = 0;
	else 
		len_buf = ft_strlen(buf);
	if (!rest)
		len_rest = 0;
	else 
		len_rest = ft_strlen(rest);
	new_rest = malloc(sizeof(char) * (len_buf + len_rest + 1));
	if (!new_rest)
	{
		new_rest = NULL;
		return (NULL);
	}
	i = 0;
	j = 0;
	while (j < len_rest)
		new_rest[i++] = rest[j++];
	j = 0;
	while (j < len_buf)
		new_rest[i++] = buf[j++];
	new_rest[i] = '\0';
	free(rest);
	return (new_rest);
}

int	verify_rest(char *rest)
{
	size_t	i;

	i = 0;
	if (!rest)
		return (0);
	while (rest[i])
	{
		if (rest[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}


char	*get_next_line(int fd)
{
	static char	*rest;
	char		buf[BUFFER_SIZE + 1];
	int			nb_octet_lu;
	char		*temp;
	char		*line;

	nb_octet_lu = 1;
	if (fd < 0)
		return (NULL);
	else if (BUFFER_SIZE <= 0)
		return (NULL);
	while (nb_octet_lu > 0)
	{
		if (verify_rest(rest))
		{
			line = extract_line(rest);
			return (line);
		}
		nb_octet_lu = read(fd, buf, BUFFER_SIZE);
		if (nb_octet_lu == -1)
		{
			free(rest);
			return (rest = NULL);
		}
		else if (nb_octet_lu == 0)
		{
			if (rest && rest[0] != 0)
			{
				line = extract_line(rest);
				free(rest);
				rest = NULL;
				return (line);
			}
			else
				return (rest);
		}
		buf[nb_octet_lu] = '\0';
		temp = ft_join(rest, buf);
		if (!temp)
			return (NULL);
		rest = temp;
	}
}

int	main(void)
{
	int		fd;
	char	*res;

	fd = open("/home/rsiba/Stud42/ProgrammingFundamentals/get_next_line/fichier.txt", O_RDONLY);
	res = get_next_line(fd);
	printf("%s", res);
	close (fd);
	return (0);
}
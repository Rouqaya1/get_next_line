/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiba <rsiba@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:49:07 by rsiba             #+#    #+#             */
/*   Updated: 2026/12/03 11:28:24 by rsiba            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include "get_next_line.h"

#define BUFFER_SIZE 8
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>

char	*ft_copy(char *line, char *buf)
{
	size_t	j;
	size_t	i;

	j = 0;
	i = 0;
	while (buf[i] != '\n' && buf[i])
		line[j++] = buf[i++];
<<<<<<< HEAD
	if (buf[i] == '\n')
		line[j++] = '\n';
	line[j] = '\0';
=======
	line[j] = '\0';
	printf("%s", line);
>>>>>>> 67e0184 (Dn le fichier gnl utils ajout de fonction strlen et ft copy reste et line (agit un peu comme un mauvais join) et check reste pour ce aui est des fct)
	return (line);
}

char	*get_next_line(int fd)
{
	char		buf[BUFFER_SIZE + 1];
	size_t		nb_octet_lu;
	size_t		i;
	static char	*reste;
	char		*result;
	char		*line;
	size_t		start_rest;

	if (fd == -1)
		return ("Probleme");
	else if (fd == EOF)
		return ("Fin de fichier");
	nb_octet_lu = 1;
	// reste = malloc(sizeof(char));
	// if (!reste)
	// 	return (NULL);
	while (nb_octet_lu > 0)
	{
		nb_octet_lu = read(fd, buf, BUFFER_SIZE);
		buf[nb_octet_lu] = '\0';
		if (nb_octet_lu <= 0)
			return ("Probleme");
		i = 0;
		while (buf[i] != 0 && buf[i] != '\n')
			i++;
		if (i > nb_octet_lu)
		{
			printf("La ya un pb voici la taille de i : %u et voici le nombre d octer lu %u", i, nb_octet_lu);
			return ("la la ya un pb");
		}
		else if (buf[i] == '\n')
			i++;
		line = malloc(sizeof(char) * (i + 1));
		if (!line)
			return (NULL);
		printf("%s\n", ft_copy(line, buf));
		// start_rest = i;
		// if (buf[i])
		// {
		// 	while (buf[i])
		// 		i++;
		// 	realloc(reste, i);
		// 	ft_copy(&reste, &buf[start_rest]);
		// }
	}
	close (fd);
	return (result);
}

int	main(void)
{
	int		fd;

	fd = open("/home/rouqa/get_next_line/fichier.txt", O_RDONLY);
	get_next_line(fd);
	return (0);
}

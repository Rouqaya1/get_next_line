/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiba <rsiba@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:49:07 by rsiba             #+#    #+#             */
/*   Updated: 2026/12/01 14:50:49 by rsiba            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include "get_next_line.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

void	ft_putstr_fd(char *c, int fd)
{
	int i = 0;
	while (c[i])
		write(fd, &c[i++], 1);
}
// Actuellemt mon code renvoie ce qu'il y a dans le fichier "fichier.txt"
//  mais s'arrete selon la taille de n 

// sans encore prendre en compte le fait qu on doit s arreteer ligne par 
// ligne il faudrait dans un premier temps affichier tout le 
// fichier qu importe la taille de n

// pour se faire il faudrait faire une boucle qui reinitialise a chaque 
// pour quil puisse afficher le reste a chaque fois  

int	main(void)
{
	int		buffer_size;
	char	buf[buffer_size + 1];
	int		fd;
	// char	*line;
	ssize_t	i;
	// int		j;
	
	fd = open("/home/rouqa/get_next_line/fichier.txt", O_RDONLY);
	if (fd == -1)	
		return (-1);
	else if (fd == EOF)
		return (0);
	buffer_size = 8;
	i = read(fd, buf, buffer_size);
	while (i > 0)
	{
		write (1, buf, i);
		i = read(fd, buf, buffer_size);
	}
	close (fd);
	return (0);
}

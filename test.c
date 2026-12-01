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
	int		fd;
	char	*line;
	int		i;
	int		j;
	
	fd = open("/home/rsiba/Stud42/ProgrammingFundamentals/get_next_line/fichier.txt", O_RDONLY);
	buffer_size = 8;
	char	buf[buffer_size + 1];
	read(fd, buf, buffer_size);
	i = 0;
	j = 0;
	while (j < buffer_size)
		line[j++] = buf[i++];
	line[j] = '\0';
	// ft_putstr_fd(line, 1);
	printf("voici : %s", line);
	return (0);
}

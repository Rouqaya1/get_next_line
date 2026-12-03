/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiba <rsiba@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:13:50 by rsiba             #+#    #+#             */
/*   Updated: 2026/12/03 12:58:58 by rsiba            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#define BUFFER_SIZE 8
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>

size_t	ft_strlen(char *s){
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

// char	check_reste(static char *reste)
// {
// 	nb_octet_lu = 1;
// 		while (nb_octet_lu > 0)
// 		{
// 			len_reste = ft_strlen(reste);
// 			nb_octet_lu = read(fd, buf, BUFFER_SIZE);
// 			if (nb_octet_lu == -1)
// 				return ("Une erreur lors de la lecture du doc");
// 			else if (nb_octet_lu == EOF)
// 				return ("Fin du document");
// 			temp = malloc(sizeof(char) * (len_reste + nb_octet_lu + 1));
// 			if (!temp)
// 				return (NULL);
// 			reste = temp;
// 			ft_copy_rest(reste, buf, len_reste);
// 			ft_copy_line(reste);
// 		}
// }

char	*ft_copy_rest(char *reste, char *buf, int len)
{
	int	i;

	i = 0;
	while (buf[i])
		reste[len++] = buf[i++];
	reste[len] = '\0';
	return (reste);
}

char	*ft_copy_line(char *reste)
{
	size_t	i;
	char	*line;

	i = 0;
	while (reste[i] != '\n')
		i++;
	if (reste[i] == '\n')
		i++;
	line = malloc(sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	i = 0;
	while (reste[i] != '\n')
	{
		line[i] = reste[i];
		i++;	
	}
	line[i] = '\0';
	printf("%s", line);
	return(line);
}


char	*get_next_line(int fd)
{
	static char *reste;
	char		*temp;
	size_t		len_reste;
	int			nb_octet_lu;
	char		buf[BUFFER_SIZE + 1];

		// ICI C EST FAUX IL FAUDRA RASSSEMBLER LE DE 2 DEUXCODE DANS UNE FONCTION PCK Y FONT LA MEME CHOSE
		// ====================================================================================================
		// Chose du chose faites j ai mis le bout dans check reste mais j ai pas encore fait les modifs pour les parametre de la fct
	reste = NULL;
	if (reste)
	{
		nb_octet_lu = 1;
		while (nb_octet_lu > 0)
		{
			len_reste = ft_strlen(reste);
			nb_octet_lu = read(fd, buf, BUFFER_SIZE);
			if (nb_octet_lu == -1)
				return ("Une erreur lors de la lecture du doc");
			else if (nb_octet_lu == EOF)
				return ("Fin du document");
			temp = malloc(sizeof(char) * (len_reste + nb_octet_lu + 1));
			if (!temp)
				return (NULL);
			reste = temp;
			ft_copy_rest(reste, buf, len_reste);
			ft_copy_line(reste);
		}
		// ICI C EST FAUX IL FAUDRA RASSSEMBLER LE DE 2 DEUXCODE DANS UNE FONCTION PCK Y FONT LA MEME CHOSE
	}
	else if (!reste)
	{
		nb_octet_lu = read(fd, buf, BUFFER_SIZE);
		if (nb_octet_lu == -1)
				return ("Une erreur lors de la lecture du doc");
			else if (nb_octet_lu == EOF)
				return ("Fin du document");
		temp = malloc(sizeof(char) * (nb_octet_lu + 1));
		len_reste = ft_strlen(reste);
		reste = temp;
		ft_copy_rest(reste, buf, len_reste);
		ft_copy_line(reste);
	}
	return (reste);
}


int	main(void)
{
	int	fd;
	char	*res;

	fd = open("/home/rsiba/Stud42/ProgrammingFundamentals/get_next_line/fichier.txt", O_RDONLY);
	res = get_next_line(fd);
	printf("%s", res);
	close (fd);
	return (0);
}
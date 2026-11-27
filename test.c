/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiba <rsiba@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 11:49:07 by rsiba             #+#    #+#             */
/*   Updated: 2026/11/27 12:54:30 by rsiba            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void ft_putstr_fd(char *s, int fd)
{
	int i = 0;
	while (s[i])
		write(fd, &s[i++], 1);
}

int	main(void)
{
	int		fd;
	size_t	n;
	ssize_t	m;
	
	fd = open("/home/rsiba/Stud42/ProgrammingFundamentals/get_next_line/fichier.txt", O_RDONLY);
	n = 80;
	char	buf[n + 1];
	m = read(fd, buf, n);
	if (m == -1)
		return (EXIT_FAILURE);
	while (m != 0)
		ft_putstr_fd(buf, 1);
	if (m == 0)
		printf("fin du document");
	buf[n] = 0;
	return (EXIT_SUCCESS);

}

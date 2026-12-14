/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsiba <rsiba@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 12:14:49 by rsiba             #+#    #+#             */
/*   Updated: 2026/12/02 10:27:24 by rsiba            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif
#ifndef GET_NEXT_LINE
# define GET_NEXT_LINE

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>

char	*get_next_line(int fd);
size_t	ft_strlen(char *s);
char	*extract_line(char *rest, size_t *len_rest);
char	*ft_join(char *rest, char *buf, size_t *capacity, size_t *len_rest);
int		verify_rest(char *rest, size_t len_rest);
void	*ft_realloc(void *rest, size_t old_size, size_t new_size);

#endif
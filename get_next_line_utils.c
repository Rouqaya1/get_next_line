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


#include "get_next_line.h"

size_t	ft_strlen(char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*extract_line(char *rest, size_t *len_rest)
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
	*len_rest = j;
	return (line);
}

void	*ft_realloc(void *ptr, size_t old_size, size_t new_size)
{
	void	*new_ptr;
	size_t	i;

	if (new_size == 0)
	{
		free(ptr);
		return (NULL);
	}
	if (!ptr)
		return (malloc(new_size));
	new_ptr = malloc(new_size);
	if (!new_ptr)
		return (NULL);
	i = 0;
	while (i < old_size && i < new_size)
	{
		((char *)new_ptr)[i] = ((char *)ptr)[i];
		i++;
	}
	free(ptr);
	return (new_ptr);
}

char	*ft_join(char *rest, char *buf, size_t *capacity, size_t *len_rest)
{
	size_t	len_buf;
	size_t	i;
	size_t	needed;
	char	*temp;
	
	len_buf = 0;
	if (buf)
		len_buf = ft_strlen(buf);
	needed = len_buf + *len_rest + 1;
	if (*capacity == 0)
		*capacity = 16;
	while (*capacity < needed)
		*capacity *= 2;
	temp = ft_realloc(rest, *len_rest + 1, *capacity);
	if (!temp)
		return (NULL);
	rest = temp;
	i = 0;
	while (i < len_buf)
		rest[(*len_rest)++] = buf[i++];
	rest[*len_rest] = '\0';
	return (rest);
}

int	verify_rest(char *rest, size_t len_rest)
{
	static size_t	i;

	if (!rest)
		return (0);
	while (i < len_rest)
	{
		if (rest[i] == '\n')
		{
			i = 0;
			return (1);
		}
		i++;
	}
	return (0);
}

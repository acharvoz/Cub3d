/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/18 14:21:09 by acharvoz          #+#    #+#             */
/*   Updated: 2024/09/18 23:13:30 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	after_stash_call(char *newline_pos, char **stash)
{
	char	*temp;

	if (newline_pos)
	{
		temp = ft_strdup(newline_pos + 1);
		if (!temp)
			return ;
		ft_free(*stash);
		*stash = temp;
		*(newline_pos + 1) = '\0';
	}
	else
	{
		ft_free(*stash);
		*stash = NULL;
	}
}

char	*stash_trim(int fd, char **ligne_finale)
{
	int		carac_lus;
	char	*read_carac;
	char	*new_ligne_finale;
	char	*newline_pos;

	new_ligne_finale = NULL;
	read_carac = malloc(BUFFER_SIZE + 1);
	if (!read_carac)
		return (NULL);
	newline_pos = ft_strchr(*ligne_finale, '\n');
	while (!newline_pos)
	{
		carac_lus = read(fd, read_carac, BUFFER_SIZE);
		if (carac_lus <= 0)
			break ;
		read_carac[carac_lus] = '\0';
		new_ligne_finale = ft_strjoin(*ligne_finale, read_carac);
		stash_trim_lines_2(new_ligne_finale, read_carac);
		ft_free(*ligne_finale);
		*ligne_finale = new_ligne_finale;
		newline_pos = ft_strchr(*ligne_finale, '\n');
	}
	ft_free(read_carac);
	return (newline_pos);
}

char	*get_next_line(int fd)
{
	char		*newline_pos;
	char		*ligne_finale;
	static char	*stash = NULL;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	ligne_finale = ft_strdup(stash);
	if (!ligne_finale)
		return (NULL);
	newline_pos = stash_trim(fd, &ligne_finale);
	if (!newline_pos && !*ligne_finale)
	{
		ft_free(ligne_finale);
		ft_free(stash);
		return (NULL);
	}
	after_stash_call(newline_pos, &stash);
	return (ligne_finale);
}

void	stash_trim_lines_2(char	*new_ligne_finale, char	*read_carac)
{
	if (!new_ligne_finale)
	{
		ft_free(read_carac);
		return ;
	}
}

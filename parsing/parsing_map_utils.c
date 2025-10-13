/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 08:47:53 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 18:51:42 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

//trouve la plus grande ligne de la map pour egaliser

void	find_max_len(t_cub	*cub)
{
	int	i;
	int	j;

	i = -1;
	while (cub->map[++i])
	{
		j = 0;
		while (cub->map[i][j])
			j++;
		if (j > cub->map_width)
			cub->map_width = j;
	}
}

//met toutes les lignes a la meme taille

void	level_all_lines(t_cub	*cub, char	**map)
{
	int	i;
	int	j;
	int	len;

	i = -1;
	while (map[++i])
	{
		len = ft_strlen(map[i]);
		j = len;
		while (j < cub->map_width)
		{
			map[i][j] = '1';
			j++;
		}
		map[i][cub->map_width] = '\0';
	}
}

//alloue et ajoute des 1 pour que toutes les lignes aient la meme taille

void	realloc_lines(t_cub *cub, char **map)
{
	int		i;
	int		len;
	char	*new_line;
	char	*old_line;

	i = 0;
	while (map[i])
	{
		len = ft_strlen(map[i]);
		if (len < cub->map_width)
		{
			new_line = malloc(sizeof(char) * (cub->map_width + 1));
			if (!new_line)
				error_exit(cub, "Malloc error\n");
			old_line = map[i];
			ft_strcpy(new_line, old_line);
			ft_memset(new_line + len, '1', cub->map_width - len);
			new_line[cub->map_width] = '\0';
			free(old_line);
			map[i] = new_line;
		}
		i++;
	}
}

//check si le charactere est valide

int	is_valid_char(char c)
{
	if (c == '0' || c == '1' || c == ' '
		|| c == 'N' || c == 'S' || c == 'E' || c == 'W')
		return (0);
	else
		return (1);
}

//trouve la taille (en ligne) de la map

int	get_map_height(t_cub *cub)
{
	int	i;

	i = 0;
	while (cub->map[i])
		i++;
	return (i);
}

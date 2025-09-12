/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_map.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 00:42:31 by acharvoz          #+#    #+#             */
/*   Updated: 2025/09/05 05:18:54 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

//map et map_cpy sont deux tableau avec ma veritable carte

int	parsing_start(int argc, char **argv, t_cub *cub)
{
	if (argc != 2)
		error_exit("Error\n : wrong number of arguments\n");
	get_file(argv[1], cub);
	free_old_map(cub);
	parse_map(cub);
	cub->map_height = get_map_height(cub);
	find_max_len(cub);
	create_map_copy(cub);
	fill_copy(cub);//avec des X
	realloc_lines(cub, cub->map);
	level_all_lines(cub, cub->map);
	cub->player_x = cub->player_x * TILE_SIZE + TILE_SIZE / 2;
	cub->player_y = cub->player_y * TILE_SIZE + TILE_SIZE / 2;
	return (0);
}

//check si le player n'a pas acces a un espace
//line len pour pouvoir checker meme les \0

void	floodfill(t_cub *cub, int x, int y)
{
	int	line_len;

	if (x < 0 || y < 0 || x >= cub->map_height)
		error_exit("Error :\nMap isn't closed properly\n");
	line_len = ft_intstrlen(cub->map_cpy[x]);
	if (y >= line_len)
		error_exit("Error :\nMap isn't closed properly\n");
	if (cub->map_cpy[x][y] == '1' || cub->map_cpy[x][y] == 'X')
		return ;
	if (cub->map_cpy[x][y] == ' ')
		error_exit("Error :\nMap isn't closed properly\n");
	cub->map_cpy[x][y] = 'X';
	floodfill(cub, x + 1, y);
	floodfill(cub, x - 1, y);
	floodfill(cub, x, y + 1);
	floodfill(cub, x, y - 1);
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

//verifie les carac de la map et stock le sens du player et sa position

void	parse_map(t_cub *cub)
{
	int		i;
	int		j;
	int		player_nbr_valid;

	i = -1;
	player_nbr_valid = 0;
	while (cub->map[++i])
	{
		j = -1;
		while (cub->map[i][++j])
		{
			if (is_player(cub->map[i][j]))
			{
				player_nbr_valid++;
				cub->player_orientation = cub->map[i][j];
				cub->player_y = i;
				cub->player_x = j;
			}
		}
	}
	if (player_nbr_valid != 1)
		error_exit("Error :\nInvalid player number\n");
	player_orientation(cub);
	cub->center_ray_dir_x = sin(cub->player_angle);
	cub->center_ray_dir_y = cos(cub->player_angle);
}

void	player_orientation(t_cub *cub)
{
	if (cub->player_orientation == 'N')
	{
		cub->dir_x = 0;
		cub->dir_y = -1;
	}
	else if (cub->player_orientation == 'S')
	{
		cub->player_angle = PI;
		cub->dir_x = 0;
		cub->dir_y = 1;
	}
	else if (cub->player_orientation == 'E')
	{
		cub->player_angle = PI / 2;
		cub->dir_x = 1;
		cub->dir_y = 0;
	}
	else if (cub->player_orientation == 'W')
	{
		cub->player_angle = -PI / 2;
		cub->dir_x = -1;
		cub->dir_y = 0;
	}
	cub->plane_x = -cub->dir_y * tan(FOV / 2);
	cub->plane_y = cub->dir_x * tan(FOV / 2);
}

//remplie la copy de X (totalement) peut etre ici origine soucis x y

void	fill_copy(t_cub *cub)
{
	int	i;
	int	j;

	i = -1;
	while (cub->map_cpy[++i])
	{
		j = -1;
		while (cub->map_cpy[i][++j])
		{
			if (is_player(cub->map_cpy[i][j]) || cub->map_cpy[i][j] == '0')
			{
				if (is_player(cub->map_cpy[i][j]))
				{
					cub->player_orientation = cub->map_cpy[i][j];
					cub->player_y = i;
					cub->player_x = j;
				}
				cub->map_cpy[i][j] = 'X';
			}
		}
	}
}

//trouve la plus grande ligne de la map pour egaliser

void	find_max_len(t_cub	*cub)
{
	int	i;
	int	j;

	i = -1;
	cub->map_width = WINDOW_WIDTH / TILE_SIZE;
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
				error_exit("Malloc error\n");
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
	return (c == '0' || c == '1' || c == ' '
		|| c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

//check si c'est un des carac du player

int	is_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub_file.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 22:22:54 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/25 21:51:47 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

//gnl du fichier

char	**get_file(char *filename, t_cub *cub)
{
	int		fd;
	char	*line;
	char	*temp;
	char	*content;

	if (!is_cub_file(filename))
		cub_filename_error(NULL);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit("Error\n : can't open file\n");
	content = ft_strdup("");
	while ((line = get_next_line(fd)) != NULL)
	{
		temp = content;
		content = ft_strjoin(content, line);
		free(temp);
		free(line);
	}
	close(fd);
	cub->map = ft_split(content, '\n');
	free(content);
	parse_textures_and_colors(cub);
	check_all_elements(cub);
	return (cub->map);
}

void	free_old_map(t_cub *cub)
{
	int i;
	char **old_map;

	old_map = cub->map;
	cub->map_cpy = map_only_copy(cub->map, cub->map_start_index);
	cub->map = cub->map_cpy;
	i = 0;
	while (old_map[i])
	{
		free(old_map[i]);
		i++;
	}
	free(old_map);
}

char	**map_only_copy(char **file, int start)
{
	int		count;
	int		i;
	char	**new_map;

	count = 0;
	while (file[start + count])
		count++;
	new_map = malloc(sizeof(char *) * (count + 1));
	if (!new_map)
		error_exit("Malloc error\n");
	i = 0;
	while (i < count)
	{
		new_map[i] = ft_strdup(file[start + i]);
		i++;
	}
	new_map[i] = NULL;
	return (new_map);
}

void	cub_filename_error(void *map)
{
	if (map)//changer pour free correctement
		free(map);
	error_exit("Error\n : wrong file extension (must be .cub)\n");
}

int	is_cub_file(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4)
		return (0);
	return (ft_strcmp(filename + len - 4, ".cub") == 0);
}

//verifie si il manque un element requis du fichier cub

int	check_all_elements(t_cub *cub)
{
	if (!cub->texture_north)
		error_exit("Error :\nMissing a texture (NO)\n");
	if (!cub->texture_south)
		error_exit("Error :\nMissing a texture (SO)\n");
	if (!cub->texture_west)
		error_exit("Error :\nMissing a texture (WE)\n");
	if (!cub->texture_east)
		error_exit("Error :\nMissing a texture (EA)\n");
	if (cub->floor_color[0] == -1 || cub->floor_color[1] == -1
		|| cub->floor_color[2] == -1)
		error_exit("Error :\nMissing a color (F)\n");
	if (cub->ceiling_color[0] == -1 || cub->ceiling_color[1] == -1
		|| cub->ceiling_color[2] == -1)
		error_exit("Error :\nMissing a color (C)\n");
	if (cub->floor_color[0] > 255 || cub->floor_color[1] > 255
		|| cub->floor_color[2] > 255)
		error_exit("Error :\nFloor color value not in scope (Floor)\n");
	if (cub->ceiling_color[0] > 255 || cub->ceiling_color[1] > 255
		|| cub->ceiling_color[2] > 255)
		error_exit("Error :\nCeiling color value not in scope (Ceiling)\n");
	return (0);
}

//compte le nombre de lignes des elements autres que la map(pour apres)

int	is_config_line(char *line)
{
	if (ft_strncmp(line, "NO ", 3) == 0 || ft_strncmp(line, "SO ", 3) == 0
		|| ft_strncmp(line, "WE ", 3) == 0 || ft_strncmp(line, "EA ", 3) == 0
		|| ft_strncmp(line, "F ", 2) == 0 || ft_strncmp(line, "C ", 2) == 0)
		return (1);
	if (line[0] == '\0' || (line[0] == ' ' && line[1] == '\0'))
		return (1);
	return (0);
}

//set les elements et le debut de la map grace a config_line

void	parse_textures_and_colors(t_cub *cub)
{
	int	i;
	int	config_lines;

	i = 0;
	config_lines = 0;
	while (cub->map[i])
	{
		if (ft_strncmp(cub->map[i], "NO ", 3) == 0)
			cub->texture_north = ft_strdup(cub->map[i] + 3);
		else if (ft_strncmp(cub->map[i], "SO ", 3) == 0)
			cub->texture_south = ft_strdup(cub->map[i] + 3);
		else if (ft_strncmp(cub->map[i], "WE ", 3) == 0)
			cub->texture_west = ft_strdup(cub->map[i] + 3);
		else if (ft_strncmp(cub->map[i], "EA ", 3) == 0)
			cub->texture_east = ft_strdup(cub->map[i] + 3);
		else if (ft_strncmp(cub->map[i], "F ", 2) == 0)
			parse_color(cub->map[i] + 2, cub->floor_color);
		else if (ft_strncmp(cub->map[i], "C ", 2) == 0)
			parse_color(cub->map[i] + 2, cub->ceiling_color);
		if (is_config_line(cub->map[i]))
			config_lines++;
		i++;
	}
	cub->map_start_index = config_lines;
}

void	parse_color(char *color_str, int *color_array)
{
	int		i;
	char	**rgb;

	rgb = ft_split(color_str, ',');
	i = 0;
	while (i < 3 && rgb[i])
	{
		color_array[i] = ft_atoi(rgb[i]);
		if (color_array[i] < 0 || color_array[i] > 255)
			error_exit("RGB values must be between 0 and 255\n");
		free(rgb[i]);
		i++;
	}
	free(rgb);
}

//map[i] = une ligne donc jalloue ligne par ligne

void	create_map_copy(t_cub *cub)
{
	int	i;

	cub->map_cpy = malloc(sizeof(char *) * (cub->map_height + 1));
	if (!cub->map_cpy)
		error_exit("Malloc error\n");
	i = 0;
	while (i < cub->map_height)
	{
		cub->map_cpy[i] = ft_strdup(cub->map[i]);
		if (!cub->map_cpy[i])
			error_exit("Malloc error\n");
		i++;
	}
	cub->map_cpy[i] = NULL;
	floodfill(cub, cub->player_y, cub->player_x);
}

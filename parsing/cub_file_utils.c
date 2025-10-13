/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub_file_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/13 08:49:16 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 19:06:22 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

//verifie si il manque un element requis du fichier cub

int	check_all_elements(t_cub *cub)
{
	if (!cub->texture_north)
		error_exit(cub, "Error :\nMissing a texture (NO)\n");
	if (!cub->texture_south)
		error_exit(cub, "Error :\nMissing a texture (SO)\n");
	if (!cub->texture_west)
		error_exit(cub, "Error :\nMissing a texture (WE)\n");
	if (!cub->texture_east)
		error_exit(cub, "Error :\nMissing a texture (EA)\n");
	if (cub->floor_color[0] == -1 || cub->floor_color[1] == -1
		|| cub->floor_color[2] == -1)
		error_exit(cub, "Error :\nMissing a color (F)\n");
	if (cub->ceiling_color[0] == -1 || cub->ceiling_color[1] == -1
		|| cub->ceiling_color[2] == -1)
		error_exit(cub, "Error :\nMissing a color (C)\n");
	if (cub->floor_color[0] > 255 || cub->floor_color[1] > 255
		|| cub->floor_color[2] > 255)
		error_exit(cub, "Error :\nFloor color value not in scope (Floor)\n");
	if (cub->ceiling_color[0] > 255 || cub->ceiling_color[1] > 255
		|| cub->ceiling_color[2] > 255)
		error_exit(cub, "Error :\nCeiling color value not in scope (Ceiling)\n");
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

void	set_texture(t_cub *cub, char **dest, char *line, int *cfg)
{
	(void)cub;
	if (*dest)
	{
		free(ft_strtrim(line + 3, " \n"));
		error_exit(cub, "Error :\nDuplicate texture\n");
	}
	*dest = ft_strtrim(line + 3, " \n");
	if (!*dest)
		error_exit(cub, "Error :\nMalloc failed\n");
	(*cfg)++;
}

void	set_color(t_cub *cub, int *color_array, char *line, int *cfg)
{
	(void) cub;
	if (color_array[0] != -1)
		error_exit(cub, "Error :\nDuplicate color\n");
	parse_color(line + 2, color_array, cub);
	(*cfg)++;
}

void	parse_textures_and_colors(t_cub *cub, char *content)
{
	int	i;
	int	config_lines;

	free(content);
	cub->floor_color[0] = -1;
	cub->ceiling_color[0] = -1;
	i = 0;
	config_lines = 0;
	while (cub->map[i])
	{
		if (ft_strncmp(cub->map[i], "NO ", 3) == 0)
			set_texture(cub, &cub->texture_north, cub->map[i], &config_lines);
		else if (ft_strncmp(cub->map[i], "SO ", 3) == 0)
			set_texture(cub, &cub->texture_south, cub->map[i], &config_lines);
		else if (ft_strncmp(cub->map[i], "WE ", 3) == 0)
			set_texture(cub, &cub->texture_west, cub->map[i], &config_lines);
		else if (ft_strncmp(cub->map[i], "EA ", 3) == 0)
			set_texture(cub, &cub->texture_east, cub->map[i], &config_lines);
		else if (ft_strncmp(cub->map[i], "F ", 2) == 0)
			set_color(cub, cub->floor_color, cub->map[i], &config_lines);
		else if (ft_strncmp(cub->map[i], "C ", 2) == 0)
			set_color(cub, cub->ceiling_color, cub->map[i], &config_lines);
		i++;
	}
	cub->map_start_index = config_lines;
}

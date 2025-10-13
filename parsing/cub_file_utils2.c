/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub_file_utils2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 18:21:45 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 18:51:37 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	parse_color(char *color_str, int *color_array, t_cub *cub)
{
	int		i;
	int		count;
	char	**rgb;

	i = 0;
	count = 0;
	while (color_str[i])
	{
		if (color_str[i] == ',' && (++count || 1))
			if (color_str[i + 1] == ',' || color_str[i + 1] == '\0')
				error_exit(cub, "Error :\nInvalid RGB format\n");
		i++;
	}
	if (count != 2)
		error_exit(cub, "Error :\nRGB must contain 3 numbers\n");
	rgb = ft_split(color_str, ',');
	i = 0;
	while (i < 3)
	{
		color_array[i] = ft_atoi(rgb[i]);
		if (color_array[i] < 0 || color_array[i] > 255)
			error_exit(cub, "Error :\nRGB values must be 0-255\n");
		free(rgb[i++]);
	}
	free(rgb);
}

//map[i] = une ligne donc jalloue ligne par ligne

void	create_map_copy(t_cub *cub)
{
	int	i;

	cub->map_cpy = malloc(sizeof(char *) * (cub->map_height + 1));
	if (!cub->map_cpy)
		error_exit(cub, "Error :\nMalloc error\n");
	i = 0;
	while (i < cub->map_height)
	{
		cub->map_cpy[i] = ft_strdup(cub->map[i]);
		if (!cub->map_cpy[i])
			error_exit(cub, "Error :\nMalloc error\n");
		i++;
	}
	cub->map_cpy[i] = NULL;
	floodfill(cub, cub->player_y, cub->player_x);
}

int	is_cub_file(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4)
		return (0);
	return (ft_strcmp(filename + len - 4, ".cub") == 0);
}

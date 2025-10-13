/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub_file.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 22:22:54 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 18:52:54 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

char	*read_file_content(int fd, t_cub *cub)
{
	char	*line;
	char	*temp;
	char	*content;

	content = ft_strdup("");
	if (!content)
		error_exit(cub, "Error :\nMalloc error\n");
	line = get_next_line(fd);
	while (line)
	{
		temp = content;
		content = ft_strjoin(content, line);
		if (!content)
			error_exit(cub, "Error :\nMalloc error\n");
		free(temp);
		free(line);
		line = get_next_line(fd);
	}
	return (content);
}

//gnl du fichier

char	**get_file(char *filename, t_cub *cub)
{
	int		fd;
	char	*content;

	if (!is_cub_file(filename))
		cub_filename_error(NULL, cub);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit(cub, "Error\n : can't open file\n");
	content = read_file_content(fd, cub);
	close(fd);
	cub->map = ft_split(content, '\n');
	if (!cub->map)
		error_exit(cub, "Error :\nMalloc error\n");
	parse_textures_and_colors(cub, content);
	check_all_elements(cub);
	return (cub->map);
}

void	free_old_map(t_cub *cub)
{
	int		i;
	char	**old_map;

	old_map = cub->map;
	cub->map_cpy = map_only_copy(cub->map, cub->map_start_index, cub);
	cub->map = cub->map_cpy;
	i = 0;
	while (old_map[i])
	{
		free(old_map[i]);
		i++;
	}
	free(old_map);
}

char	**map_only_copy(char **file, int start, t_cub *cub)
{
	int		count;
	int		i;
	char	**new_map;

	count = 0;
	while (file[start + count])
		count++;
	new_map = malloc(sizeof(char *) * (count + 1));
	if (!new_map)
		error_exit(cub, "Malloc error\n");
	i = 0;
	while (i < count)
	{
		new_map[i] = ft_strdup(file[start + i]);
		i++;
	}
	new_map[i] = NULL;
	return (new_map);
}

void	cub_filename_error(void *map, t_cub *cub)
{
	if (map)
		free(map);
	error_exit(cub, "Error\n : wrong file extension (must be .cub)\n");
}

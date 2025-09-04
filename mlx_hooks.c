/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_hooks.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 03:46:49 by acharvoz          #+#    #+#             */
/*   Updated: 2025/09/05 00:09:44 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	calculate_center_point(t_cub *cub)
{
	cub->center_point_x = cub->player_x + cub->center_ray_dir_x * (cub->wall_distance / 2);
	cub->center_point_y = cub->player_y + cub->center_ray_dir_y * (cub->wall_distance / 2);
}
int	move_forward(t_cub *cub)
{
	double	new_x;
	double	new_y;
	double	move_speed;
	int		map_x;
	int		map_y;

	move_speed = 5.0;
	new_x = cub->player_x + cub->center_ray_dir_x * move_speed;
	new_y = cub->player_y + cub->center_ray_dir_y * move_speed;
	map_x = x_index(new_x);
	map_y = y_index(new_y);
	if (!in_range(cub, map_y, map_x)
		|| cub->map_cpy[map_y][map_x] == '1'
		|| !check_collision(cub, new_x, new_y))
		return (0);
	cub->player_x = new_x;
	cub->player_y = new_y;
	return (0);
}

int	move_backward(t_cub *cub)
{
	double	new_x;
	double	new_y;
	double	move_speed;
	int		map_x;
	int		map_y;

	move_speed = 5.0;
	new_x = cub->player_x - cub->center_ray_dir_x * move_speed;
	new_y = cub->player_y - cub->center_ray_dir_y * move_speed;
	map_x = x_index(new_x);
	map_y = y_index(new_y);
	if (!in_range(cub, map_y, map_x)
		|| cub->map_cpy[map_y][map_x] == '1'
		|| !check_collision(cub, new_x, new_y))
		return (0);
	cub->player_x = new_x;
	cub->player_y = new_y;
	return (0);
}

int	move_left(t_cub *cub)
{
	double	new_x;
	double	new_y;
	double	move_speed;
	int		map_x;
	int		map_y;

	move_speed = 5.0;
	new_x = cub->player_x + cub->center_ray_dir_y * move_speed;
	new_y = cub->player_y - cub->center_ray_dir_x * move_speed;
	map_x = x_index(new_x);
	map_y = y_index(new_y);
	if (!in_range(cub, map_y, map_x)
		|| cub->map_cpy[map_y][map_x] == '1'
		|| !check_collision(cub, new_x, new_y))
		return (0);
	cub->player_x = new_x;
	cub->player_y = new_y;
	return (0);
}

int	move_right(t_cub *cub)
{
	double	new_x;
	double	new_y;
	double	move_speed;
	int		map_x;
	int		map_y;

	move_speed = 5.0;
	new_x = cub->player_x - cub->center_ray_dir_y * move_speed;
	new_y = cub->player_y + cub->center_ray_dir_x * move_speed;
	map_x = x_index(new_x);
	map_y = y_index(new_y);
	if (!in_range(cub, map_y, map_x)
		|| cub->map_cpy[map_y][map_x] == '1'
		|| !check_collision(cub, new_x, new_y))
		return (0);
	cub->player_x = new_x;
	cub->player_y = new_y;
	return (0);
}

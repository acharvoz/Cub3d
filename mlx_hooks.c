/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_hooks.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 03:46:49 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 18:51:19 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	calculate_center_point(t_cub *cub)
{
	cub->center_point_x = cub->player_x + cub->center_ray_dir_x
		* (cub->wall_distance / 2);
	cub->center_point_y = cub->player_y + cub->center_ray_dir_y
		* (cub->wall_distance / 2);
}

int	move_forward(t_cub *cub)
{
	double	move_step;
	double	new_x;
	double	new_y;

	move_step = cub->move_speed;
	new_x = cub->player_x + cub->dir_x * move_step;
	new_y = cub->player_y + cub->dir_y * move_step;
	if (check_collision(cub, new_x, new_y))
	{
		cub->player_x = new_x;
		cub->player_y = new_y;
	}
	return (0);
}

int	move_backward(t_cub *cub)
{
	double	move_step;
	double	new_x;
	double	new_y;

	move_step = cub->move_speed;
	new_x = cub->player_x - cub->dir_x * move_step;
	new_y = cub->player_y - cub->dir_y * move_step;
	if (check_collision(cub, new_x, new_y))
	{
		cub->player_x = new_x;
		cub->player_y = new_y;
	}
	return (0);
}

int	move_left(t_cub *cub)
{
	double	move_step;
	double	new_x;
	double	new_y;

	move_step = cub->move_speed / 1.7;
	new_x = cub->player_x - cub->plane_x * move_step;
	new_y = cub->player_y - cub->plane_y * move_step;
	if (check_collision(cub, new_x, new_y))
	{
		cub->player_x = new_x;
		cub->player_y = new_y;
	}
	return (0);
}

int	move_right(t_cub *cub)
{
	double	move_step;
	double	new_x;
	double	new_y;

	move_step = cub->move_speed / 1.7;
	new_x = cub->player_x + cub->plane_x * move_step;
	new_y = cub->player_y + cub->plane_y * move_step;
	if (check_collision(cub, new_x, new_y))
	{
		cub->player_x = new_x;
		cub->player_y = new_y;
	}
	return (0);
}

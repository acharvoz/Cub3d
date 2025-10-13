/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window_screen.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 01:43:25 by acharvoz          #+#    #+#             */
/*   Updated: 2025/10/13 17:39:42 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//initialise les variables de la mlx

int	init_mlx(t_cub *cub)
{
	cub->mlx_ptr = mlx_init();
	if (!cub->mlx_ptr)
		return (-1);
	return (0);
}

//lance la fenetre

void	*create_window(t_cub *cub)
{
	cub->window_width = 1920;
	cub->window_height = 1080;
	cub->win_ptr = mlx_new_window(cub->mlx_ptr, cub->window_width,
			cub->window_height, "Cub3d");
	if (!cub->win_ptr)
		return (NULL);
	return (cub->win_ptr);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: acharvoz <acharvoz@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 01:17:23 by acharvoz          #+#    #+#             */
/*   Updated: 2025/08/25 20:54:50 by acharvoz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

//changer pour clean exit

void	error_exit(char *msg)
{
	printf("%s", msg);
	exit(EXIT_FAILURE);
}

int	close_event(t_cub *cub)
{
	//destroy_images(g);
	if (cub->win_ptr)
		mlx_destroy_window(cub->mlx_ptr, cub->win_ptr);
	mlx_destroy_display(cub->mlx_ptr);
	//free(cub->mlx_ptr);
	//ft_free_struct_and_exit(g);
	exit(0);
}

//touche echap

int	esc_keypress(t_cub *cub)
{
	printf("I thought you liked my game..\n");
	close_event(cub);
	return (0);
}

//strlen avec un int pour faciliter

int	ft_intstrlen(char *str)
{
	int	len;

	len = 0;
	while (str[len])
		len++;
	return (len);
}

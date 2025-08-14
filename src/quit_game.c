/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quit_game.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 12:51:16 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/11 12:51:17 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	free_level(t_data *data)
{
	int	i;

	i = 0;
	while (data->level[i])
		free(data->level[i++]);
	free(data->level);
	data->level = NULL;
}

void	destroy_images(t_data *data)
{
	mlx_destroy_image(data->mlx_ptr, data->elem.tree);
	mlx_destroy_image(data->mlx_ptr, data->elem.exit);
	mlx_destroy_image(data->mlx_ptr, data->elem.exit_open);
	mlx_destroy_image(data->mlx_ptr, data->elem.enemy);
	mlx_destroy_image(data->mlx_ptr, data->elem.item);
	mlx_destroy_image(data->mlx_ptr, data->elem.empty);
	mlx_destroy_image(data->mlx_ptr, data->player.sprite[0]);
	mlx_destroy_image(data->mlx_ptr, data->player.sprite[1]);
	mlx_destroy_image(data->mlx_ptr, data->player.sprite[2]);
	mlx_destroy_image(data->mlx_ptr, data->player.sprite[3]);
}

int	quit_game(t_data *data)
{
	free_level(data);
	free(data->collectibles);
	destroy_images(data);
	mlx_destroy_window(data->mlx_ptr, data->win_ptr);
	mlx_destroy_display(data->mlx_ptr);
	free(data->mlx_ptr);
	exit(0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 12:40:02 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/11 12:40:03 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	init_player(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (data->level[y])
	{
		x = 0;
		while (data->level[y][x])
		{
			if (data->level[y][x] == 'P')
			{
				data->player.pos_x = x + 1;
				data->player.pos_y = y + 1;
			}
			else if (data->level[y][x] == 'C')
				data->items++;
			x++;
		}
		y++;
	}
	data->remaining_items = data->items;
	set_items_positions(data);
}

void	init_data(t_data *data, char *str)
{
	char	*path;

	data->moves = -1;
	data->items = 0;
	data->is_resolvable = 0;
	data->cur_frame = 0;
	data->player_frame = 0;
	data->remaining_items = 0;
	data->errors = 0;
	data->can_move = 1;
	data->mlx_ptr = mlx_init();
	path = ft_strjoin("maps/", str);
	read_level(path, data);
	free(path);
	load_elem(data);
}

int	animate_player(t_data *data)
{
	data->cur_frame++;
	if (data->cur_frame > 20000)
	{
		data->player_frame++;
		if (data->player_frame > 3)
			data->player_frame = 0;
		mlx_put_image_to_window(data->mlx_ptr, data->win_ptr,
			data->player.sprite[data->player_frame],
			data->player.pos_x * SIZE -32, data->player.pos_y * SIZE - 32);
		data->cur_frame = 0;
	}
	return (0);
}

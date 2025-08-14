/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 12:22:47 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/11 12:22:48 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	check_quit(t_data *data)
{
	int	x;
	int	y;
	int	o;

	x = 0;
	y = 0;
	o = 1;
	while (data->level[y])
	{
		while (data->level[y][x])
		{
			if (data->level[y][x] != -1)
				o = 0;
			x++;
		}
		y++;
	}
	if (o == 1)
	{
		data->can_move = 1;
		quit_game(data);
	}
	return (o);
}

void	render_at_pos(t_data *data, int x, int y)
{
	render_rect(data, (t_rect){x * SIZE + 32, y * SIZE + 32,
		32, 32, 0x000000});
}

int	get_next_pos(t_data *data, int pos_x, int pos_y)
{
	check_quit(data);
	if (pos_y - 1 > -1 && data->level[pos_y - 1][pos_x] != -1)
	{
		data->level[pos_y - 1][pos_x] = -1;
		render_at_pos(data, pos_x, pos_y - 1);
	}
	if (pos_x - 1 > -1 && data->level[pos_y][pos_x - 1] != -1)
	{
		data->level[pos_y][pos_x - 1] = -1;
		render_at_pos(data, pos_x - 1, pos_y);
	}
	if (pos_y + 1 < data->map_size.height && data->level[pos_y + 1]
		[pos_x] != -1)
	{
		data->level[pos_y + 1][pos_x] = -1;
		render_at_pos(data, pos_x, pos_y + 1);
	}
	if (pos_x + 1 < data->map_size.width && data->level[pos_y][pos_x + 1] != -1)
	{
		data->level[pos_y][pos_x + 1] = -1;
		render_at_pos(data, pos_x + 1, pos_y);
	}
	return (1);
}

void	find_next_pos(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (data->level[y])
	{
		x = 0;
		while (data->level[y][x])
		{
			if (data->level[y][x] == -1)
				get_next_pos(data, x, y);
			x++;
		}
		y++;
	}
}

int	death_anim(t_data *data)
{
	data->cur_frame++;
	if (data->cur_frame > 2400)
	{
		data->level[data->door_pos_y][data->door_pos_x] = -1;
		render_rect(data, (t_rect){data->door_pos_x * SIZE + 32,
			data->door_pos_y * 32 + 16, 32, 32, 0x000000});
		find_next_pos(data);
		data->cur_frame = 0;
	}
	return (0);
}

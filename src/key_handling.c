/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_handling.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 12:42:42 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/11 12:42:43 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	handle_keypress(int keysym, t_data *data)
{
	if (keysym == XK_Escape)
		quit_game(data);
	else if ((keysym == UP || keysym == DOWN || keysym == LEFT
			|| keysym == RIGHT)
		&& data->can_move == 1)
	{
		mlx_put_image_to_window(data->mlx_ptr, data->win_ptr, data->elem.empty,
			data->player.pos_x * SIZE -32, data->player.pos_y * SIZE - 32);
		if (keysym == UP && check_collision(data, data->player.pos_x,
				data->player.pos_y - 1) == 0)
			data->player.pos_y -= 1;
		else if (keysym == LEFT && check_collision(data, data->player.pos_x - 1,
				data->player.pos_y) == 0)
			data->player.pos_x -= 1;
		else if (keysym == DOWN && check_collision(data, data->player.pos_x,
				data->player.pos_y + 1) == 0)
			data->player.pos_y += 1;
		else if (keysym == RIGHT && check_collision(data,
				data->player.pos_x + 1, data->player.pos_y) == 0)
			data->player.pos_x += 1;
		mlx_put_image_to_window(data->mlx_ptr, data->win_ptr,
			data->player.sprite[0], data->player.pos_x * SIZE - 32,
			data->player.pos_y * SIZE -32);
	}
	return (0);
}

void	check_reachability(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->items)
	{
		if (data->collectibles[i].is_reach == 0)
		{
			data->errors += write(1, "ERROR! Item not reachable !\n", 28);
			return ;
		}
		i++;
	}
}

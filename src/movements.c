/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movements.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 12:48:48 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/11 12:48:49 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	put_nbr(int nb)
{
	if (nb > 9)
	{
		put_nbr(nb / 10);
		put_nbr(nb % 10);
	}
	else
	{
		nb += 48;
		write(1, &nb, 1);
	}
}

void	count_move(t_data *data)
{
	char	*str;
	char	*nb;

	data->moves++;
	nb = ft_itoa(data->moves);
	str = ft_strjoin("Moves: ", nb);
	write(1, "\rMoves: ", 8);
	put_nbr(data->moves);
	render_rect(data, (t_rect){0, data->map_size.height * SIZE + 20,
		128, 64, 0x000000});
	mlx_string_put(data->mlx_ptr, data->win_ptr, 16, data->map_size.height
		* SIZE + 40, 0xFFFFFF, str);
	free(str);
	free(nb);
}

void	open_exit(t_data *data)
{
	mlx_put_image_to_window(data->mlx_ptr, data->win_ptr, data->elem.exit_open,
		data->door_pos_x * SIZE + 32, data->door_pos_y * SIZE + 32);
}

int	pickup_items(t_data *data, int x, int y)
{
	data->level[y - 1][x - 1] = '0';
	data->remaining_items--;
	if (data->remaining_items == 0)
		open_exit(data);
	return (0);
}

int	check_collision(t_data *data, int x, int y)
{
	int	i;

	i = 0;
	if (data->level[y - 1][x - 1] == '1')
		i = 1;
	else if (data->level[y - 1][x - 1] == 'C')
		i = pickup_items(data, x, y);
	else if (data->level[y - 1][x - 1] == 'E')
	{
		if (data->remaining_items > 0)
			i = 1;
		else
		{
			count_move(data);
			i = quit_game(data);
		}
	}
	else if (data->level[y - 1][x - 1] == 'X')
	{
		start_death_anim(data);
		i = 0;
	}
	if (i == 0)
		count_move(data);
	return (i);
}

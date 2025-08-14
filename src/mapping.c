/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mapping.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 12:47:22 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/11 12:47:23 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	render_rect(t_data *data, t_rect rect)
{
	int	i;
	int	j;

	if (data->win_ptr == NULL)
		return (1);
	i = rect.y;
	while (i < rect.y + rect.height)
	{
		j = rect.x;
		while (j < rect.x + rect.width)
			mlx_pixel_put(data->mlx_ptr, data->win_ptr, j++, i, rect.color);
		++i;
	}
	return (0);
}

void	load_elem(t_data *data)
{
	int	size;

	size = SIZE;
	data->elem.empty = mlx_xpm_file_to_image(data->mlx_ptr,
			"./assets/empty.xpm", &size, &size);
	data->elem.tree = mlx_xpm_file_to_image(data->mlx_ptr,
			"./assets/tree.xpm", &size, &size);
	data->player.sprite[0] = mlx_xpm_file_to_image(data->mlx_ptr,
			"./assets/player1.xpm", &size, &size);
	data->player.sprite[1] = mlx_xpm_file_to_image(data->mlx_ptr,
			"./assets/player2.xpm", &size, &size);
	data->player.sprite[2] = mlx_xpm_file_to_image(data->mlx_ptr,
			"./assets/player3.xpm", &size, &size);
	data->player.sprite[3] = mlx_xpm_file_to_image(data->mlx_ptr,
			"./assets/player4.xpm", &size, &size);
	data->elem.enemy = mlx_xpm_file_to_image(data->mlx_ptr,
			"./assets/enemy.xpm", &size, &size);
	data->elem.item = mlx_xpm_file_to_image(data->mlx_ptr,
			"./assets/item.xpm", &size, &size);
	data->elem.exit = mlx_xpm_file_to_image(data->mlx_ptr,
			"./assets/exit.xpm", &size, &size);
	data->elem.exit_open = mlx_xpm_file_to_image(data->mlx_ptr,
			"./assets/exit_open.xpm", &size, &size);
	data->win_ptr = mlx_new_window(data->mlx_ptr, data->map_size.width * SIZE
			+ SIZE, data->map_size.height * SIZE + SIZE + 24, "Forest Wizard");
}

void	*check_frame(t_data *data, int x, int y)
{
	void	*frame;
	char	c;

	c = data->level[y][x];
	if (c == '1')
		frame = data->elem.tree;
	else if (c == '0')
		frame = data->elem.empty;
	else if (c == 'C')
		frame = data->elem.item;
	else if (c == 'X')
		frame = data->elem.enemy;
	else if (c == 'P')
		frame = data->player.sprite[0];
	else if (c == 'E')
		frame = data->elem.exit;
	return (frame);
}

int	parse_map(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (data->level[y])
	{
		x = 0;
		while (data->level[y][x])
		{
			mlx_put_image_to_window(data->mlx_ptr, data->win_ptr,
				check_frame(data, x, y), x * SIZE + SIZE / 2,
				y * SIZE + SIZE / 2);
			if (data->level[y][x] == 'E')
			{
				data->door_pos_x = x;
				data->door_pos_y = y;
			}
			x++;
		}
		y++;
	}
	return (0);
}

void	start_death_anim(t_data *data)
{
	mlx_loop_hook(data->mlx_ptr, &death_anim, data);
	data->can_move = 0;
}

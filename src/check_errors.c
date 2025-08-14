/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 12:29:17 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/11 12:29:19 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	find_exit(t_data *data)
{
	int	x;
	int	y;

	y = 0;
	while (data->level[y])
	{
		x = 0;
		while (data->level[y][x])
		{
			if (data->level[y][x] == 'E')
			{
				data->door_pos_x = x;
				data->door_pos_y = y;
				return ;
			}
			x++;
		}
		y++;
	}
}

void	check_errors2(t_data *data)
{
	if (check_items(data->level) == 0)
		data->errors += write(1, "ERROR NO ITEM !\n", 16);
	if (data->is_resolvable == 0)
		data->errors += write(1, "ERROR NO ACCESS !\n", 18);
	if (check_doubles(data->level) == 1)
		data->errors += write(1, "ERROR PROBLEM WITH PLAYER OR EXIT !\n", 36);
	if (check_chars(data->level) == 1)
		data->errors += write(1, "ERROR CHAR !\n", 13);
}

void	check_errors(t_data *data, char *level)
{
	int	i;

	i = 0;
	if (check_walls(data->level) == 0)
		data->errors += write(1, "ERROR WALLS !\n", 14);
	while (i < data->items)
	{
		data->level = ft_split(level);
		check_access(data, data->collectibles[i].pos_x,
			data->collectibles[i].pos_y, i);
		free_level(data);
		i++;
	}
	data->level = ft_split(level);
	check_access(data, data->door_pos_x,
		data->door_pos_y, EXIT);
	free_level(data);
	data->level = ft_split(level);
	check_reachability(data);
	check_errors2(data);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   level.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 12:46:18 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/11 12:46:19 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	set_items_positions(t_data *data)
{
	int	x;
	int	y;
	int	items;

	y = 0;
	data->collectibles = (t_coll *)malloc(sizeof(t_coll) * data->items);
	if (!data->collectibles)
		return ;
	items = 0;
	while (data->level[y])
	{
		x = 0;
		while (data->level[y][x])
		{
			if (data->level[y][x] == 'C')
			{
				data->collectibles[items].is_reach = 0;
				data->collectibles[items].pos_x = x;
				data->collectibles[items].pos_y = y;
				items++;
			}
			x++;
		}
		y++;
	}
}

void	set_level_size(char *str, t_data *data)
{
	int	i;
	int	y;

	i = 0;
	y = 0;
	data->map_size.height = 0;
	data->map_size.width = 0;
	while (str[i])
	{
		if (str[i] == '\n' && data->map_size.width == 0)
			data->map_size.width = i;
		if (str[i] == '\n' || str[i] == '\0')
			y++;
		i++;
	}
	data->map_size.height = y;
}

void	read_level(char *path, t_data *data)
{
	int		fd;
	int		rd_bytes;
	char	*level;

	fd = open(path, O_RDONLY);
	if (fd == -1)
	{
		write(1, "Map Error\n", 11);
		exit (0);
	}
	level = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!level)
		return ;
	rd_bytes = read(fd, level, BUFFER_SIZE);
	if (rd_bytes == -1)
		return (free(level));
	level[rd_bytes] = '\0';
	close(fd);
	set_level_size(level, data);
	data->level = ft_split(level);
	find_exit(data);
	init_player(data);
	check_errors(data, level);
	free(level);
}

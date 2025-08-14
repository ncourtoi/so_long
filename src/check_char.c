/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_char.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/13 11:27:40 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/13 11:27:41 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	check_chars(char **level)
{
	int	x;
	int	y;

	y = 0;
	while (level[y])
	{
		x = 0;
		while (level[y][x])
		{
			if (level[y][x] != 'P' && level[y][x] != 'E'
				&& level[y][x] != 'C' &&
				level[y][x] != 'C' && level[y][x] != '1' && level[y][x] != '0'
				&& level[y][x] != 'X')
				return (1);
			x++;
		}
		y++;
	}
	return (0);
}

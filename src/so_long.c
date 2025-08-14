/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 12:51:43 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/11 12:51:44 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	main(int ac, char **av)
{
	t_data	data;

	if (ac != 2)
		return (0);
	init_data(&data, av[1]);
	if (!data.level || data.errors > 0)
		return (quit_game(&data));
	parse_map(&data);
	mlx_loop_hook(data.mlx_ptr, &animate_player, &data);
	mlx_hook(data.win_ptr, KeyPress, KeyPressMask, &handle_keypress, &data);
	mlx_hook(data.win_ptr, 17, 0, &quit_game, &data);
	mlx_loop(data.mlx_ptr);
	quit_game(&data);
}

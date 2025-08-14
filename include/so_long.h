/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ncourtoi <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 12:53:19 by ncourtoi          #+#    #+#             */
/*   Updated: 2023/12/11 12:53:20 by ncourtoi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../mlx/mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>
# include <stdint.h>

# define WINDOW_WIDTH 800
# define WINDOW_HEIGHT 600
# define BUFFER_SIZE 1024
# define SIZE 64
# define EXIT -1

# define MLX_ERROR 1

# define UP 119
# define LEFT 97
# define DOWN 115
# define RIGHT 100

typedef struct s_player
{
	int		pos_x;
	int		pos_y;
	void	*sprite[4];
}	t_player;

typedef struct s_collectible
{
	int	pos_x;
	int	pos_y;
	int	is_reach;
}	t_coll;

typedef struct s_elem
{
	void	*tree;
	void	*empty;
	void	*enemy;
	void	*item;
	void	*exit;
	void	*exit_open;
}			t_elem;

typedef struct s_map
{
	int	height;
	int	width;
}		t_map;

typedef struct s_data
{
	void		*mlx_ptr;
	void		*win_ptr;
	char		**level;
	t_elem		elem;
	t_map		map_size;
	t_coll		*collectibles;
	t_player	player;
	int			cur_frame;
	int			player_frame;
	int			moves;
	int			remaining_items;
	int			is_resolvable;
	int			errors;
	int			can_move;
	int			items;
	int			door_pos_x;
	int			door_pos_y;
}	t_data;

typedef struct s_rect
{
	int	x;
	int	y;
	int	width;
	int	height;
	int	color;
}		t_rect;

int		parse_map(t_data *data);
int		handle_keypress(int keysym, t_data *data);
int		render_rect(t_data *data, t_rect rect);
int		quit_game(t_data *data);
int		death_anim(t_data *data);
int		animate_player(t_data *data);
int		check_collision(t_data *data, int x, int y);
int		check_walls(char **level);
int		check_doubles(char **level);
int		check_items(char **level);
int		check_chars(char **level);
void	check_errors2(t_data *data);
void	read_level(char *path, t_data *data);
void	set_items_positions(t_data *data);
void	load_elem(t_data *data);
void	find_exit(t_data *data);
void	check_reachability(t_data *data);
void	init_player(t_data *data);
void	init_data(t_data *data, char *str);
void	check_errors(t_data *data, char *level);
void	free_level(t_data *data);
void	start_death_anim(t_data *data);
void	check_access(t_data *data, int x, int y, int is_item);
void	count_move(t_data *data);
char	**ft_split(char const *s);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_itoa(int n);

#endif

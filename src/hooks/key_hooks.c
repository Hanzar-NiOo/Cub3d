/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hooks.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:58:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

int	close_hook_mlx(void *param)
{
	(void)param;
	exit(0);
}

static void	handle_door_scan(t_data *data)
{
	int		i;
	int		nx;
	int		ny;
	double	dists[3];

	dists[0] = 0.7;
	dists[1] = 1.1;
	dists[2] = 1.4;
	i = -1;
	while (++i < 3)
	{
		nx = (int)(data->player.pos_x + data->player.dir_x * dists[i]);
		ny = (int)(data->player.pos_y + data->player.dir_y * dists[i]);
		if (data->map[ny][nx] == 'D' || data->map[ny][nx] == 'O')
		{
			if (data->map[ny][nx] == 'D')
				data->map[ny][nx] = 'O';
			else
				data->map[ny][nx] = 'D';
			break ;
		}
	}
}

static void	key_press_extended(int keycode, t_data *data)
{
	if (keycode == K_RIGHT)
		data->rotate_right = 1;
	if (keycode == K_LEFT)
		data->rotate_left = 1;
	if (keycode == K_1 && data->weapons_owned[0])
		data->curr_weapon = 0;
	if (keycode == K_2 && data->weapons_owned[1])
		data->curr_weapon = 1;
	if (keycode == K_3 && data->weapons_owned[2])
		data->curr_weapon = 2;
	if (keycode == K_4 && data->weapons_owned[3])
		data->curr_weapon = 3;
	if (keycode == K_TAB)
		data->show_inventory = !data->show_inventory;
	if (keycode == K_SHIFT)
		toggle_ads(data, 1);
	if (keycode == K_ENTER)
		data->is_firing = 1;
	if (keycode == K_SPACE)
		handle_door_scan(data);
}

int	key_press(int keycode, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (keycode == K_ESC)
		close_hook_mlx(data);
	if (keycode == K_W || keycode == K_UP)
		data->move_forward = 1;
	if (keycode == K_S || keycode == K_DOWN)
		data->move_back = 1;
	if (keycode == K_A)
		data->move_left = 1;
	if (keycode == K_D)
		data->move_right = 1;
	key_press_extended(keycode, data);
	return (0);
}

int	key_release(int keycode, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (keycode == K_W || keycode == K_UP)
		data->move_forward = 0;
	if (keycode == K_S || keycode == K_DOWN)
		data->move_back = 0;
	if (keycode == K_A)
		data->move_left = 0;
	if (keycode == K_D)
		data->move_right = 0;
	if (keycode == K_RIGHT)
		data->rotate_right = 0;
	if (keycode == K_LEFT)
		data->rotate_left = 0;
	if (keycode == K_SHIFT)
		toggle_ads(data, 0);
	if (keycode == K_ENTER)
	{
		data->is_firing = 0;
		data->spin_timer = 0;
	}
	return (0);
}

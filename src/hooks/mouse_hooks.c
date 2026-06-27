/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_hooks.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <hko-ko@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/10 12:00:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

int	mouse_hook(int x, int y, void *param)
{
	t_data		*data;
	static int	prev_x = 400;
	int			delta_x;

	data = (t_data *)param;
	(void)y;
	delta_x = x - prev_x;
	if (delta_x != 0)
		rotate_player(data, delta_x * 0.003);
	prev_x = x;
	if (x > WIN_WIDTH - 100 || x < 100)
	{
		mlx_mouse_move(data->win, WIN_WIDTH / 2, WIN_HEIGHT / 2);
		prev_x = WIN_WIDTH / 2;
	}
	return (0);
}

int	mouse_click_hook(int button, int x, int y, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	(void)x;
	(void)y;
	if (button == 1)
		data->is_firing = 1;
	if (button == 2)
		toggle_ads(data, !data->is_ads);
	return (0);
}

int	mouse_release_hook(int button, int x, int y, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	(void)x;
	(void)y;
	if (button == 1)
	{
		data->is_firing = 0;
		data->spin_timer = 0;
	}
	return (0);
}

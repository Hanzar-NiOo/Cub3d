/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 14:30:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 17:08:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIN_WIDTH || y < 0 || y >= WIN_HEIGHT)
		return ;
	dst = img->addr + (y * img->line_len + x * (img->bpp / 8));
	*(unsigned int *)dst = color;
}

void	draw_rectangle(t_img *img, int d[4], int color)
{
	int	i;
	int	j;

	i = -1;
	while (++i < d[3])
	{
		j = -1;
		while (++j < d[2])
			my_mlx_pixel_put(img, d[0] + j, d[1] + i, color);
	}
}

void	handle_combat_state(t_data *data)
{
	if (data->is_shooting > 0)
		data->is_shooting--;
	if (data->curr_weapon == 3 && data->is_firing)
	{
		data->spin_timer += 0.05;
		if (data->spin_timer > 1.0)
		{
			data->spin_timer = 1.0;
			if (rand() % 4 == 0 && fire_weapon(data))
				data->is_shooting = 5;
		}
	}
	else if (data->is_firing && data->is_shooting == 0)
	{
		if (fire_weapon(data))
		{
			if (data->curr_weapon == 1)
				data->is_shooting = 30;
			else
				data->is_shooting = 10;
		}
	}
}

static void	draw_fx_pixel(t_data *data, int x, int y, int timer)
{
	if (timer > 0 && (x + y) % 4 == 0)
		my_mlx_pixel_put(&data->canvas, x, y, 0xFF0000);
	if (data->is_shooting > 0 && (x * x + y * y) % 20 == 0)
		my_mlx_pixel_put(&data->canvas, x, y, 0xFFFF00);
}

void	render_fx(t_data *data)
{
	int	x;
	int	y;

	if (data->hit_timer <= 0 && data->is_shooting <= 0)
		return ;
	y = -1;
	while (++y < WIN_HEIGHT)
	{
		x = -1;
		while (++x < WIN_WIDTH)
			draw_fx_pixel(data, x, y, (int)(data->hit_timer * 100));
	}
	if (data->hit_timer > 0)
		data->hit_timer -= 0.05;
}

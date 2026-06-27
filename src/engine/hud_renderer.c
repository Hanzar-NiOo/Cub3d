/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_renderer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 14:32:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:37:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	draw_bars(t_data *data)
{
	int	i;
	int	j;
	int	rect[4];

	rect[0] = 95;
	rect[1] = WIN_HEIGHT - 65;
	rect[2] = 210;
	rect[3] = 45;
	draw_rectangle(&data->canvas, rect, 0x111111);
	i = -1;
	while (++i < 15)
	{
		j = -1;
		while (++j < data->hud_hp * 2)
			my_mlx_pixel_put(&data->canvas, 100 + j, WIN_HEIGHT - 60 + i,
				0x00FF00);
	}
	i = -1;
	while (++i < 10)
	{
		j = -1;
		while (++j < data->hud_armor * 2)
			my_mlx_pixel_put(&data->canvas, 100 + j, WIN_HEIGHT - 40 + i,
				0x0000FF);
	}
}

static void	draw_prog_pixel(t_data *data, double prog, int col)
{
	int	i;
	int	j;

	i = -1;
	while (++i < 10)
	{
		j = -1;
		while (++j < (int)(prog * 200))
			my_mlx_pixel_put(&data->canvas, WIN_WIDTH - 210 + j, WIN_HEIGHT - 40
				+ i, col);
	}
}

void	draw_spawner_bar(t_data *data)
{
	int		col;
	double	prog;
	int		rect[4];

	prog = (30.0 - data->spawn_timer) / 30.0;
	if (prog < 0)
		prog = 0;
	if (prog > 1)
		prog = 1;
	col = 0xFFFF00;
	if (data->has_pickup && (rand() % 2 == 0))
		col = 0xFFFFFF;
	rect[0] = WIN_WIDTH - 210;
	rect[1] = WIN_HEIGHT - 40;
	rect[2] = 200;
	rect[3] = 10;
	draw_rectangle(&data->canvas, rect, 0x333333);
	draw_prog_pixel(data, prog, col);
}

void	draw_hud(t_data *data)
{
	draw_bars(data);
	draw_spawner_bar(data);
	draw_weapon_view(data);
	draw_inventory_view(data);
	draw_minimap(data);
	if (data->is_ads)
		draw_ads_ring(data);
}

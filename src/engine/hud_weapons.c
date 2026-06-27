/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_weapons.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 15:35:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:35:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

static void	draw_weapon_pixel(t_data *data, t_img *tex, int x, int y)
{
	int				sx;
	int				sy;
	int				tx;
	int				ty;
	unsigned int	c;

	sx = (WIN_WIDTH - (1024 / 3)) / 2;
	sy = (WIN_HEIGHT - (1024 / 3)) + 10;
	tx = x * 3;
	ty = y * 3;
	if (tx < tex->width && ty < tex->height)
	{
		c = *(unsigned int *)(tex->addr + (ty * tex->line_len + tx
					* (tex->bpp / 8)));
		if (c != 0 && (c & 0xFFFFFF) != 0xFF00FF)
			my_mlx_pixel_put(&data->canvas, sx + x, sy + y, (int)c);
	}
}

void	draw_weapon_view(t_data *data)
{
	t_img	*w_tex;
	int		x;
	int		y;

	w_tex = &data->weapon_tex[data->curr_weapon];
	if (!w_tex->img || !w_tex->addr)
		return ;
	y = -1;
	while (++y < w_tex->height / 3)
	{
		x = -1;
		while (++x < w_tex->width / 3)
			draw_weapon_pixel(data, w_tex, x, y);
	}
}

static void	draw_inv_slot_pixel(t_data *data, int bx, int by, int w)
{
	int				i;
	int				j;
	int				col;
	t_img			*tex;
	unsigned int	tc;

	i = -1;
	while (++i < 80)
	{
		j = -1;
		while (++j < 120)
		{
			if (i < 2 || i > 77 || j < 2 || j > 117)
			{
				col = 0x00FF00;
				if (data->curr_weapon == w)
					col = 0xFFFFFF;
				my_mlx_pixel_put(&data->canvas, bx + j, by + i, col);
			}
			else if (i > 5 && i < 75 && j > 10 && j < 110)
			{
				tex = &data->weapon_tex[w];
				tc = *(unsigned int *)(tex->addr + ((i * 12) * tex->line_len
							+ (j * 8) * (tex->bpp / 8)));
				if ((tc & 0xFFFFFF) != 0xFF00FF)
					my_mlx_pixel_put(&data->canvas, bx + j, by + i, (int)tc);
			}
		}
	}
}

void	draw_inventory_view(t_data *data)
{
	int	w;
	int	bx;
	int	by;

	if (!data->show_inventory)
		return ;
	w = -1;
	while (++w < 4)
	{
		if (!data->weapons_owned[w])
			continue ;
		bx = ((WIN_WIDTH - (510)) / 2) + (w * 130);
		by = WIN_HEIGHT - 180;
		draw_inv_slot_pixel(data, bx, by, w);
	}
}

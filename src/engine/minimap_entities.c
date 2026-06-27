/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_entities.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 15:30:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:30:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

static int	get_sprite_minimap_color(t_sprite *s)
{
	if (s->type == 1)
		return (0x00FF00);
	if (s->type == 2)
		return (0x0000FF);
	if (s->type == 3)
		return (0xFFFF00);
	return (0xFF0000);
}

void	draw_minimap_entities(t_data *data, int size)
{
	int	i;
	int	r;
	int	c;
	int	col;

	i = -1;
	while (++i < data->sprite_count)
	{
		if (!data->sprites[i].is_alive)
			continue ;
		col = get_sprite_minimap_color(&data->sprites[i]);
		r = -1;
		while (++r < 3)
		{
			c = -1;
			while (++c < 3)
				my_mlx_pixel_put(&data->canvas, 10 + (int)(data->sprites[i].x
						* size) + r, 10 + (int)(data->sprites[i].y * size)
					+ c, col);
		}
	}
}

void	draw_player_icon(t_data *data, int size)
{
	int	r;
	int	c;
	int	i;

	r = -1;
	while (++r < 4)
	{
		c = -1;
		while (++c < 4)
			my_mlx_pixel_put(&data->canvas, 10 + (int)(data->player.pos_x
					* size) + r, 10 + (int)(data->player.pos_y * size)
				+ c, 0x0000FF);
	}
	i = -1;
	while (++i < 10)
		my_mlx_pixel_put(&data->canvas, 10 + (int)(data->player.pos_x * size)
			+ 2 + (int)(data->player.dir_x * i), 10 + (int)(data->player.pos_y
				* size) + 2 + (int)(data->player.dir_y * i), 0x00FF00);
}

static void	draw_ring_pixel(t_data *data, int c_x, int c_y, int rad)
{
	int	i;
	int	j;

	i = -rad - 1;
	while (++i <= rad)
	{
		j = -rad - 1;
		while (++j <= rad)
		{
			if (i * i + j * j >= (rad - 2) * (rad - 2)
				&& i * i + j * j <= rad * rad)
				my_mlx_pixel_put(&data->canvas, c_x + i, c_y + j, 0x00FF00);
		}
	}
}

void	draw_ads_ring(t_data *data)
{
	int	c_x;
	int	c_y;
	int	i;
	int	j;

	c_x = WIN_WIDTH / 2;
	c_y = WIN_HEIGHT / 2;
	draw_ring_pixel(data, c_x, c_y, 40);
	i = -3;
	while (++i <= 2)
	{
		j = -3;
		while (++j <= 2)
			my_mlx_pixel_put(&data->canvas, c_x + i, c_y + j, 0x00FF00);
	}
}

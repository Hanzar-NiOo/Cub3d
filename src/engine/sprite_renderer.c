/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_renderer.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 15:22:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:22:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

static int	calc_sprite_tex_x(t_data *data, t_sprite *s, int stripe, int s_h)
{
	double	inv;
	double	tf_x;
	double	tf_y;
	int		s_scr_x;
	int		t_x;

	inv = 1.0 / (data->player.plane_x * data->player.dir_y
			- data->player.dir_x * data->player.plane_y);
	tf_x = inv * (data->player.dir_y * (s->x - data->player.pos_x)
			- data->player.dir_x * (s->y - data->player.pos_y));
	tf_y = inv * (-data->player.plane_y * (s->x - data->player.pos_x)
			+ data->player.plane_x * (s->y - data->player.pos_y));
	s_scr_x = (int)((WIN_WIDTH / 2.0) * (1 + tf_x / tf_y));
	t_x = (int)(256 * (stripe - (-s_h / 2 + s_scr_x)) * s->tex->width / s_h)
		/ 256;
	return (t_x);
}

static void	draw_stripe_pixel(t_data *data, t_sprite *s, int stripe, int y)
{
	unsigned int	c;
	int				d;
	int				t_y;
	int				s_h;
	int				t_x;
	double			inv;
	double			tf_y;

	inv = 1.0 / (data->player.plane_x * data->player.dir_y
			- data->player.dir_x * data->player.plane_y);
	tf_y = inv * (-data->player.plane_y * (s->x - data->player.pos_x)
			+ data->player.plane_x * (s->y - data->player.pos_y));
	s_h = abs((int)(WIN_HEIGHT / tf_y));
	if (stripe < 0 || stripe >= WIN_WIDTH || tf_y >= data->z_buffer[stripe])
		return ;
	t_x = calc_sprite_tex_x(data, s, stripe, s_h);
	d = y * 256 - WIN_HEIGHT * 128 + s_h * 128;
	t_y = ((d * (double)s->tex->height) / s_h) / 256;
	if (t_x >= 0 && t_x < (int)s->tex->width && t_y >= 0
		&& t_y < (int)s->tex->height)
	{
		c = *(unsigned int *)(s->tex->addr + (t_y * s->tex->line_len
					+ t_x * (s->tex->bpp / 8)));
		if (c != 0 && (c & 0xFFFFFF) != 0xFF00FF)
			my_mlx_pixel_put(&data->canvas, stripe, y, (int)c);
	}
}

void	draw_sprite_stripe(t_data *data, t_sprite *s, int stripe, int s_h)
{
	int				y;
	int				d_s_y;
	int				d_e_y;

	d_s_y = -s_h / 2 + WIN_HEIGHT / 2 + (int)(sin(0.1 + s->id) * 15.0);
	if (d_s_y < 0)
		d_s_y = 0;
	d_e_y = s_h / 2 + WIN_HEIGHT / 2 + (int)(sin(0.1 + s->id) * 15.0);
	if (d_e_y >= WIN_HEIGHT)
		d_e_y = WIN_HEIGHT - 1;
	y = d_s_y - 1;
	while (++y < d_e_y)
		draw_stripe_pixel(data, s, stripe, y);
}

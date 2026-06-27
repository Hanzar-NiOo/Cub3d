/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_projection.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 15:18:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 16:40:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	draw_floor_ceiling(t_data *data)
{
	int	y;
	int	x;
	int	color;

	y = -1;
	while (++y < WIN_HEIGHT)
	{
		x = -1;
		while (++x < WIN_WIDTH)
		{
			if (y < WIN_HEIGHT / 2)
				color = data->ceil_color;
			else
				color = data->floor_color;
			my_mlx_pixel_put(&data->canvas, x, y, color);
		}
	}
}

static void	calc_tex_coords(t_data *data, t_ray *ray, t_img *tex, int *tex_x)
{
	double	wall_x;

	if (ray->side == 0)
		wall_x = data->player.pos_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		wall_x = data->player.pos_x + ray->perp_wall_dist * ray->ray_dir_x;
	wall_x -= floor(wall_x);
	*tex_x = (int)(wall_x * (double)tex->width);
	if ((ray->side == 0 && ray->ray_dir_x > 0)
		|| (ray->side == 1 && ray->ray_dir_y < 0))
		*tex_x = tex->width - *tex_x - 1;
}

static void	draw_wall_pixel(t_data *data, t_ray *ray, t_img *t, int x)
{
	int				y;
	int				t_v[2];
	double			s[2];
	unsigned int	color;

	calc_tex_coords(data, ray, t, &t_v[0]);
	s[0] = 1.0 * t->height / ray->line_height;
	s[1] = (ray->draw_start - WIN_HEIGHT / 2.0 + ray->line_height / 2.0) * s[0];
	y = ray->draw_start - 1;
	while (++y < ray->draw_end)
	{
		t_v[1] = (int)s[1];
		if (t_v[1] < 0)
			t_v[1] = 0;
		if (t_v[1] >= (int)t->height)
			t_v[1] = t->height - 1;
		s[1] += s[0];
		color = *(unsigned int *)(t->addr + (t_v[1] * t->line_len
					+ (t_v[0] % t->width) * (t->bpp / 8)));
		my_mlx_pixel_put(&data->canvas, x, y, (int)color);
	}
}

void	draw_vertical_line(t_data *data, int x, t_ray *ray)
{
	int		tex_num;
	t_img	*tex;

	if (ray->hit_type == 1)
		tex_num = 4;
	else if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			tex_num = 3;
		else
			tex_num = 2;
	}
	else
	{
		if (ray->ray_dir_y > 0)
			tex_num = 1;
		else
			tex_num = 0;
	}
	tex = &data->tex[tex_num];
	if (!tex->img || !tex->addr)
		return ;
	data->z_buffer[x] = ray->perp_wall_dist;
	draw_wall_pixel(data, ray, tex, x);
}

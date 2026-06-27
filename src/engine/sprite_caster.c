/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_caster.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 16:50:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	sort_sprites(t_data *data)
{
	int			i;
	int			j;
	t_sprite	temp;

	i = -1;
	while (++i < data->sprite_count)
		data->sprites[i].dist = pow(data->player.pos_x - data->sprites[i].x, 2)
			+ pow(data->player.pos_y - data->sprites[i].y, 2);
	i = -1;
	while (++i < data->sprite_count - 1)
	{
		j = i;
		while (++j < data->sprite_count)
		{
			if (data->sprites[i].dist < data->sprites[j].dist)
			{
				temp = data->sprites[i];
				data->sprites[i] = data->sprites[j];
				data->sprites[j] = temp;
			}
		}
	}
}

void	handle_energy_drain(t_data *data)
{
	if (data->curr_weapon == 0)
		data->hud_armor -= 2;
	else if (data->curr_weapon == 1)
		data->hud_armor -= 5;
	else if (data->curr_weapon == 2)
		data->hud_armor -= 10;
	else if (data->curr_weapon == 3)
		data->hud_armor -= 1;
	if (data->hud_armor < 0)
		data->hud_armor = 0;
	if (data->hud_armor == 0 && data->curr_weapon > 0)
	{
		data->weapons_owned[data->curr_weapon] = 0;
		data->curr_weapon = 0;
	}
}

static void	calc_sprite_proj(t_data *data, t_sprite *s, int *s_h, int *start_x)
{
	double	inv;
	double	tf_x;
	double	tf_y;
	double	s_x;
	double	s_y;

	s_x = s->x - data->player.pos_x;
	s_y = s->y - data->player.pos_y;
	inv = 1.0 / (data->player.plane_x * data->player.dir_y
			- data->player.dir_x * data->player.plane_y);
	tf_x = inv * (data->player.dir_y * s_x - data->player.dir_x * s_y);
	tf_y = inv * (-data->player.plane_y * s_x + data->player.plane_x * s_y);
	if (tf_y < 0.1)
	{
		*s_h = -1;
		return ;
	}
	*s_h = abs((int)(WIN_HEIGHT / tf_y));
	*start_x = -(*s_h) / 2 + (int)((WIN_WIDTH / 2.0) * (1 + tf_x / tf_y));
}

static void	draw_sprite_pixels(t_data *data, t_sprite *s, int s_h, int start_x)
{
	int	end_x;
	int	stripe;

	end_x = s_h / 2 + (int)(start_x + s_h / 2);
	if (start_x < 0)
		start_x = 0;
	if (end_x >= WIN_WIDTH)
		end_x = WIN_WIDTH - 1;
	stripe = start_x - 1;
	while (++stripe < end_x)
		if (s->dist > 0 && s->dist < 500)
			draw_sprite_stripe(data, s, stripe, s_h);
}

void	render_sprites(t_data *data)
{
	int	i;
	int	s_h;
	int	start_x;

	handle_sprite_interactions(data);
	sort_sprites(data);
	i = -1;
	while (++i < data->sprite_count)
	{
		if (!data->sprites[i].is_alive || !data->sprites[i].tex)
			continue ;
		calc_sprite_proj(data, &data->sprites[i], &s_h, &start_x);
		if (s_h < 0)
			continue ;
		draw_sprite_pixels(data, &data->sprites[i], s_h, start_x);
	}
}

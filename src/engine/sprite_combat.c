/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_combat.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 15:24:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 17:05:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

static void	move_sprite_entity(t_data *data, int i, double dx, double dy)
{
	double	dist;
	double	next_x;
	double	next_y;

	dist = sqrt(dx * dx + dy * dy);
	if (dist < 15.0 && dist > 0.8)
	{
		next_x = data->sprites[i].x + (dx / dist) * 0.02;
		next_y = data->sprites[i].y + (dy / dist) * 0.02;
		if (data->map[(int)data->sprites[i].y][(int)next_x] == '0')
			data->sprites[i].x = next_x;
		if (data->map[(int)next_y][(int)data->sprites[i].x] == '0')
			data->sprites[i].y = next_y;
	}
	if (dist <= 0.8)
	{
		data->hud_hp -= 0.5;
		data->hit_timer = 0.5;
		if (data->hud_hp < 0)
			data->hud_hp = 0;
	}
}

void	update_enemies(t_data *data)
{
	int		i;
	double	dx;
	double	dy;

	i = -1;
	while (++i < data->sprite_count)
	{
		if (!data->sprites[i].is_alive || data->sprites[i].type != 0)
			continue ;
		dx = data->player.pos_x - data->sprites[i].x;
		dy = data->player.pos_y - data->sprites[i].y;
		move_sprite_entity(data, i, dx, dy);
	}
}

static int	is_sprite_in_crosshair(t_data *data, t_sprite *s)
{
	double	inv;
	double	tf[2];
	double	sp[2];
	double	sx;

	sp[0] = s->x - data->player.pos_x;
	sp[1] = s->y - data->player.pos_y;
	inv = 1.0 / (data->player.plane_x * data->player.dir_y
			- data->player.dir_x * data->player.plane_y);
	tf[0] = inv * (data->player.dir_y * sp[0] - data->player.dir_x * sp[1]);
	tf[1] = inv * (-data->player.plane_y * sp[0]
			+ data->player.plane_x * sp[1]);
	if (tf[1] > 0.1)
	{
		sx = (WIN_WIDTH / 2.0) * (1 + tf[0] / tf[1]);
		if (fabs(sx - WIN_WIDTH / 2.0) < 50.0)
			return (1);
	}
	return (0);
}

void	shoot_at_enemies(t_data *data, double dmg)
{
	int		i;
	double	inv;
	double	tf_y;

	i = -1;
	while (++i < data->sprite_count)
	{
		if (!data->sprites[i].is_alive || data->sprites[i].type != 0)
			continue ;
		if (is_sprite_in_crosshair(data, &data->sprites[i]))
		{
			inv = 1.0 / (data->player.plane_x * data->player.dir_y
					- data->player.dir_x * data->player.plane_y);
			tf_y = inv * (-data->player.plane_y * (data->sprites[i].x
						- data->player.pos_x) + data->player.plane_x
					* (data->sprites[i].y - data->player.pos_y));
			if (tf_y >= data->z_buffer[WIN_WIDTH / 2])
				continue ;
			data->sprites[i].health -= dmg;
			if (data->sprites[i].health <= 0)
				data->sprites[i].is_alive = 0;
			break ;
		}
	}
}

int	fire_weapon(t_data *data)
{
	double	dmg;
	double	mult;

	if (data->hud_ammo <= 0 || data->hud_armor <= 0)
		return (0);
	data->hud_ammo--;
	mult = 1.0;
	if (data->hud_armor > 80)
		mult = 1.5;
	else if (data->hud_armor > 50)
		mult = 1.25;
	dmg = 10.0;
	if (data->curr_weapon == 0)
		dmg = 40.0;
	else if (data->curr_weapon == 1)
		dmg = 80.0;
	else if (data->curr_weapon == 2)
		dmg = 100.0;
	else if (data->curr_weapon == 3)
		dmg = 20.0;
	shoot_at_enemies(data, dmg * mult);
	handle_energy_drain(data);
	return (1);
}

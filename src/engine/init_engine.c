/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_engine.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <hko-ko@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 14:37:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 14:37:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"
#include <time.h>
#include <stdlib.h>

void	init_player_stats(t_data *data)
{
	data->floor_color = -1;
	data->ceil_color = -1;
	data->player.move_speed = 0.08;
	data->player.rot_speed = 0.05;
	data->hud_hp = 100;
	data->hud_armor = 50;
	data->hud_ammo = 100;
	data->weapons_owned[0] = 1;
	data->weapons_owned[1] = 1;
	data->spawn_timer = 15.0;
}

static void	find_safe_spawn(t_data *data, double *x, double *y, int id)
{
	int	r;
	int	c;
	int	attempts;
	int	len;

	attempts = -1;
	while (++attempts < 1000)
	{
		r = rand() % data->map_height;
		len = ft_strlen(data->map[r]);
		if (len <= 0)
			continue ;
		c = rand() % len;
		if (data->map[r][c] == '0')
		{
			*x = c + 0.5;
			*y = r + 0.5;
			return ;
		}
	}
	*x = 1.5 + (id % 2);
	*y = 1.5 + (id % 3);
}

static void	init_group(t_data *data, int count, int type, t_img *tex)
{
	int	i;

	i = -1;
	while (++i < count && data->sprite_count < 90)
	{
		find_safe_spawn(data, &data->sprites[data->sprite_count].x,
			&data->sprites[data->sprite_count].y, data->sprite_count);
		data->sprites[data->sprite_count].id = data->sprite_count;
		data->sprites[data->sprite_count].is_alive = 1;
		data->sprites[data->sprite_count].type = type;
		data->sprites[data->sprite_count].tex = tex;
		data->sprites[data->sprite_count].health = 100.0;
		data->sprite_count++;
	}
}

void	init_starting_entities(t_data *data)
{
	data->sprite_count = 0;
	init_group(data, data->conf_enemy, 0, &data->robot_tex);
	init_group(data, data->conf_medkit, 1, &data->medkit_tex);
	init_group(data, data->conf_armor, 2, &data->armor_tex);
	init_group(data, data->conf_weapon, 3, &data->weapon_crate_tex);
	data->sprites[data->sprite_count].is_alive = 0;
}

void	init_data(t_data *data)
{
	ft_memset(data, 0, sizeof(t_data));
	srand(time(NULL));
	init_player_stats(data);
}

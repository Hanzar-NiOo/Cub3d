/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   spawner.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <hko-ko@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 14:36:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 14:36:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	deploy_supply_drop(t_data *data, int rx, int ry)
{
	int	rv;

	data->sprites[7].x = rx + 0.5;
	data->sprites[7].y = ry + 0.5;
	data->sprites[7].is_alive = 1;
	rv = rand() % 100;
	if (rv < 10)
	{
		data->sprites[7].type = 1;
		data->sprites[7].tex = &data->medkit_tex;
	}
	else if (rv < 20)
	{
		data->sprites[7].type = 2;
		data->sprites[7].tex = &data->armor_tex;
	}
	else
	{
		data->sprites[7].id = 7;
		data->sprites[7].type = 3;
		data->sprites[7].tex = &data->weapon_crate_tex;
	}
	data->has_pickup = 1;
	data->spawn_timer = 15.0;
	data->sprite_count = 8;
}

void	update_spawner(t_data *data)
{
	int	rx;
	int	ry;
	int	attempts;

	if (data->has_pickup || !data->map)
		return ;
	data->spawn_timer -= 0.016;
	if (data->spawn_timer > 0)
		return ;
	attempts = -1;
	while (++attempts < 100)
	{
		ry = rand() % data->map_height;
		if (ry < 0 || ry >= data->map_height || !data->map[ry])
			continue ;
		rx = rand() % ft_strlen(data->map[ry]);
		if (data->map[ry][rx] == '0')
		{
			deploy_supply_drop(data, rx, ry);
			break ;
		}
	}
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_interactions.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 16:55:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 16:55:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	handle_sprite_interactions(t_data *data)
{
	int		i;
	double	dx;
	double	dy;

	i = -1;
	while (++i < data->sprite_count)
	{
		if (data->sprites[i].is_alive && data->sprites[i].type > 0)
		{
			dx = data->player.pos_x - data->sprites[i].x;
			dy = data->player.pos_y - data->sprites[i].y;
			if (sqrt(dx * dx + dy * dy) < 0.6)
			{
				if (data->sprites[i].type == 1)
					data->hud_hp = 100;
				else if (data->sprites[i].type == 2)
					data->hud_armor = 100;
				else if (data->sprites[i].type == 3)
				{
					data->hud_ammo = 100;
					data->hud_armor = 100;
					if (!data->weapons_owned[1])
						data->weapons_owned[1] = 1;
					else if (!data->weapons_owned[2])
						data->weapons_owned[2] = 1;
					else if (!data->weapons_owned[3])
						data->weapons_owned[3] = 1;
				}
				data->sprites[i].is_alive = 0;
			}
		}
	}
}

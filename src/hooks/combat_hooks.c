/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   combat_hooks.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <hko-ko@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/10 12:00:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	shoot_weapon(t_data *data)
{
	if (data->hud_ammo <= 0)
		return ;
	data->is_shooting = 5;
	data->hud_ammo--;
	fire_weapon(data);
}

static void	apply_zoom(t_data *data, double factor)
{
	data->player.plane_x *= factor;
	data->player.plane_y *= factor;
}

void	toggle_ads(t_data *data, int enable)
{
	if (enable && !data->is_ads)
	{
		apply_zoom(data, 0.3);
		data->is_ads = 1;
	}
	else if (!enable && data->is_ads)
	{
		apply_zoom(data, 1.0 / 0.3);
		data->is_ads = 0;
	}
}

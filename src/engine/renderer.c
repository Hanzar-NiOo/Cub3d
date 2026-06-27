/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   renderer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:20:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

static void	render_scene(t_data *data)
{
	t_ray	ray;
	int		x;

	draw_floor_ceiling(data);
	x = -1;
	while (++x < WIN_WIDTH)
	{
		init_ray(&ray, data, x);
		calc_step(&ray, data);
		perform_dda(&ray, data);
		calc_line(&ray);
		draw_vertical_line(data, x, &ray);
	}
	render_sprites(data);
}

int	render_frame(void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (!data->canvas.img)
		return (0);
	if (data->hud_hp <= 0)
	{
		printf("\n[MISSION FAILED] TERMINATED.\n");
		close_hook_mlx(data);
	}
	update_spawner(data);
	render_scene(data);
	draw_hud(data);
	handle_combat_state(data);
	render_fx(data);
	mlx_put_image_to_window(data->mlx, data->win, data->canvas.img, 0, 0);
	return (0);
}

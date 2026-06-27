/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 15:55:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:55:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

void	move_player(t_data *data, double move_x, double move_y)
{
	if (data->map[(int)data->player.pos_y]
		[(int)(data->player.pos_x + move_x)] != '1' &&
		data->map[(int)data->player.pos_y]
		[(int)(data->player.pos_x + move_x)] != 'D')
		data->player.pos_x += move_x;
	if (data->map[(int)(data->player.pos_y + move_y)]
		[(int)data->player.pos_x] != '1' &&
		data->map[(int)(data->player.pos_y + move_y)]
		[(int)data->player.pos_x] != 'D')
		data->player.pos_y += move_y;
}

void	rotate_player(t_data *data, double rot_dir)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = data->player.dir_x;
	data->player.dir_x = data->player.dir_x * cos(rot_dir)
		- data->player.dir_y * sin(rot_dir);
	data->player.dir_y = old_dir_x * sin(rot_dir)
		+ data->player.dir_y * cos(rot_dir);
	old_plane_x = data->player.plane_x;
	data->player.plane_x = data->player.plane_x * cos(rot_dir)
		- data->player.plane_y * sin(rot_dir);
	data->player.plane_y = old_plane_x * sin(rot_dir)
		+ data->player.plane_y * cos(rot_dir);
}

void	handle_movement(t_data *data)
{
	if (data->move_forward)
		move_player(data, data->player.dir_x * data->player.move_speed,
			data->player.dir_y * data->player.move_speed);
	if (data->move_back)
		move_player(data, -data->player.dir_x * data->player.move_speed,
			-data->player.dir_y * data->player.move_speed);
	if (data->move_left)
		move_player(data, -data->player.plane_x * data->player.move_speed,
			-data->player.plane_y * data->player.move_speed);
	if (data->move_right)
		move_player(data, data->player.plane_x * data->player.move_speed,
			data->player.plane_y * data->player.move_speed);
	if (data->rotate_left)
		rotate_player(data, -data->player.rot_speed);
	if (data->rotate_right)
		rotate_player(data, data->player.rot_speed);
}

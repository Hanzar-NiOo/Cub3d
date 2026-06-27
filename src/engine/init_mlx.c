/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:17:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

int	init_mlx_module(t_data *data)
{
	data->mlx = mlx_init();
	if (!data->mlx)
		return (1);
	data->win = mlx_new_window(data->mlx, WIN_WIDTH, WIN_HEIGHT, "cub3D");
	if (!data->win)
		return (1);
	data->canvas.img = mlx_new_image(data->mlx, WIN_WIDTH, WIN_HEIGHT);
	data->canvas.addr = mlx_get_data_addr(data->canvas.img, &data->canvas.bpp,
			&data->canvas.line_len, &data->canvas.endian);
	data->ui_img.img = mlx_new_image(data->mlx, WIN_WIDTH, WIN_HEIGHT);
	data->ui_img.addr = mlx_get_data_addr(data->ui_img.img, &data->ui_img.bpp,
			&data->ui_img.line_len, &data->ui_img.endian);
	return (0);
}

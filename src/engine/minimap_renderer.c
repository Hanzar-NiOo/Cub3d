/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_renderer.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 14:31:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 16:44:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

static int	get_tile_color(char tile)
{
	if (tile == '1')
		return (0x888888);
	if (tile == 'D')
		return (0xAAAA00);
	if (tile == 'O')
		return (0x00AAAA);
	if (tile == '0')
		return (0x222222);
	return (0);
}

void	draw_minimap(t_data *data)
{
	int	x;
	int	y;
	int	size;
	int	rect[4];
	int	color;

	size = 4;
	y = -1;
	while (data->map[++y])
	{
		x = -1;
		while (data->map[y][++x])
		{
			rect[0] = 10 + x * size;
			rect[1] = 10 + y * size;
			rect[2] = size;
			rect[3] = size;
			color = get_tile_color(data->map[y][x]);
			if (color != 0)
				draw_rectangle(&data->canvas, rect, color);
		}
	}
	draw_minimap_entities(data, size);
	draw_player_icon(data, size);
}

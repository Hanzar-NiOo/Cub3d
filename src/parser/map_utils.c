/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <hko-ko@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/10 12:00:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

static int	is_valid_char(char c, int *player_count)
{
	if (c == '0' || c == '1' || c == ' ' || c == 'D' || c == '\n' || c == '\r')
		return (1);
	if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
	{
		(*player_count)++;
		return (1);
	}
	return (0);
}

int	validate_map(char **map, t_data *data)
{
	int	y;
	int	x;
	int	player_count;

	player_count = 0;
	y = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (!is_valid_char(map[y][x], &player_count))
				return (0);
			x++;
		}
		y++;
	}
	if (player_count != 1)
		return (0);
	data->map_height = y;
	return (1);
}

int	is_closed(char **map, int x, int y, int height)
{
	if (y < 0 || y >= height || x < 0 || !map[y][x] || map[y][x] == ' ')
		return (0);
	if (map[y][x] == '1' || map[y][x] == 'V')
		return (1);
	map[y][x] = 'V';
	return (is_closed(map, x + 1, y, height)
		&& is_closed(map, x - 1, y, height)
		&& is_closed(map, x, y + 1, height)
		&& is_closed(map, x, y - 1, height));
}

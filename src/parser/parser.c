/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 16:35:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

static void	set_player_dir(t_data *data, char c)
{
	data->player.dir_x = 0;
	data->player.dir_y = 0;
	data->player.plane_x = 0;
	data->player.plane_y = 0;
	if (c == 'N' || c == 'S')
	{
		data->player.dir_y = 1;
		data->player.plane_x = -0.66;
		if (c == 'N')
		{
			data->player.dir_y = -1;
			data->player.plane_x = 0.66;
		}
	}
	else if (c == 'E' || c == 'W')
	{
		data->player.dir_x = -1;
		data->player.plane_y = -0.66;
		if (c == 'E')
		{
			data->player.dir_x = 1;
			data->player.plane_y = 0.66;
		}
	}
}

static int	init_player_pos(t_data *data)
{
	int	y;
	int	x;

	y = -1;
	while (data->map[++y])
	{
		x = -1;
		while (data->map[y][++x])
		{
			if (ft_strchr("NSEW", data->map[y][x]))
			{
				data->player.pos_x = x + 0.5;
				data->player.pos_y = y + 0.5;
				set_player_dir(data, data->map[y][x]);
				data->map[y][x] = '0';
				return (1);
			}
		}
	}
	return (0);
}

static void	store_map(t_list *map_list, t_data *data)
{
	int		i;
	t_list	*tmp;

	data->map = ft_calloc(ft_lstsize(map_list) + 1, sizeof(char *));
	if (!data->map)
		return ;
	i = 0;
	tmp = map_list;
	while (tmp)
	{
		data->map[i++] = ft_strdup((char *)tmp->content);
		tmp = tmp->next;
	}
}

static void	handle_line(char *line, t_data *data, int *parsed, t_list **m_list)
{
	if (*parsed < 6 && !is_empty_line(line))
	{
		parse_identifier(line, data);
		(*parsed)++;
	}
	else if (*parsed == 6 && !is_empty_line(line))
		ft_lstadd_back(m_list, ft_lstnew(ft_strdup(line)));
}

int	parse_cub(char *file, t_data *data)
{
	int		fd;
	char	*line;
	int		parsed;
	t_list	*map_list;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (1);
	parsed = 0;
	map_list = NULL;
	line = get_next_line(fd);
	while (line)
	{
		handle_line(line, data, &parsed, &map_list);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	store_map(map_list, data);
	ft_lstclear(&map_list, free);
	if (!data->map || !validate_map(data->map, data) || !init_player_pos(data))
		return (1);
	return (0);
}

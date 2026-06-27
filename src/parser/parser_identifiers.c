/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_identifiers.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 15:48:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:48:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

int	is_empty_line(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (1);
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

int	parse_color(char *str)
{
	char	**rgb;
	int		d[3];
	int		i;

	rgb = ft_split(str, ',');
	if (!rgb || !rgb[0] || !rgb[1] || !rgb[2])
		return (-1);
	d[0] = ft_atoi(rgb[0]);
	d[1] = ft_atoi(rgb[1]);
	d[2] = ft_atoi(rgb[2]);
	i = 0;
	while (rgb[i])
		free(rgb[i++]);
	free(rgb);
	if (d[0] < 0 || d[0] > 255 || d[1] < 0 || d[1] > 255 || d[2] < 0
		|| d[2] > 255)
		return (-1);
	return (d[0] << 16 | d[1] << 8 | d[2]);
}

static void	assign_path(char **target, char *value)
{
	if (*target)
		free(*target);
	*target = ft_strtrim(value, " \t\n");
}

void	parse_identifier(char *line, t_data *data)
{
	char	**split;
	int		i;

	split = ft_split(line, ' ');
	if (!split || !split[0])
		return ;
	if (ft_strncmp(split[0], "NO", 3) == 0)
		assign_path(&data->no_path, split[1]);
	else if (ft_strncmp(split[0], "SO", 3) == 0)
		assign_path(&data->so_path, split[1]);
	else if (ft_strncmp(split[0], "WE", 3) == 0)
		assign_path(&data->we_path, split[1]);
	else if (ft_strncmp(split[0], "EA", 3) == 0)
		assign_path(&data->ea_path, split[1]);
	else if (ft_strncmp(split[0], "F", 2) == 0)
		data->floor_color = parse_color(split[1]);
	else if (ft_strncmp(split[0], "C", 2) == 0)
		data->ceil_color = parse_color(split[1]);
	i = 0;
	while (split[i])
		free(split[i++]);
	free(split);
}

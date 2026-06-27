/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:42:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

static int	validate_textures(t_data *data)
{
	int	i;

	i = -1;
	while (++i < 5)
		if (!data->tex[i].img)
			return (1);
	i = -1;
	while (++i < 4)
		if (!data->weapon_tex[i].img)
			return (1);
	if (!data->robot_tex.img || !data->medkit_tex.img
		|| !data->armor_tex.img || !data->weapon_crate_tex.img)
		return (1);
	return (0);
}

static void	load_accessory_textures(t_data *data)
{
	data->robot_tex = load_texture_xpm(data, "textures/robot.xpm");
	data->medkit_tex = load_texture_xpm(data, "textures/medkit.xpm");
	data->armor_tex = load_texture_xpm(data, "textures/armor.xpm");
	data->weapon_crate_tex = load_texture_xpm(data, "textures/weapon.xpm");
}

int	setup_textures(t_data *data)
{
	int		i;
	char	*paths[4];

	paths[0] = "textures/rifle.xpm";
	paths[1] = "textures/shotgun.xpm";
	paths[2] = "textures/plasma.xpm";
	paths[3] = "textures/chaingun.xpm";
	data->tex[0] = load_texture_xpm(data, data->no_path);
	data->tex[1] = load_texture_xpm(data, data->so_path);
	data->tex[2] = load_texture_xpm(data, data->we_path);
	data->tex[3] = load_texture_xpm(data, data->ea_path);
	data->tex[4] = load_texture_xpm(data, "textures/door.xpm");
	i = -1;
	while (++i < 4)
		data->weapon_tex[i] = load_texture_xpm(data, paths[i]);
	load_accessory_textures(data);
	if (validate_textures(data))
		return (1);
	return (0);
}

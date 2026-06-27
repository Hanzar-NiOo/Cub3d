/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_loader.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 15:40:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 15:40:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/cub3d.h"

t_img	load_texture_xpm(t_data *data, char *path)
{
	t_img	res;

	ft_memset(&res, 0, sizeof(t_img));
	if (!path)
		return (res);
	res.img = mlx_xpm_file_to_image(data->mlx, path, &res.width, &res.height);
	if (!res.img)
		return (res);
	res.addr = mlx_get_data_addr(res.img, &res.bpp, &res.line_len, &res.endian);
	return (res);
}

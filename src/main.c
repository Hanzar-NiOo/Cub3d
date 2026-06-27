/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 16:36:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/cub3d.h"

void	error_exit(char *msg, t_data *data)
{
	(void)data;
	ft_putstr_fd("Error\n", 2);
	if (msg)
		ft_putstr_fd(msg, 2);
	ft_putstr_fd("\n", 2);
	exit(1);
}

int	main_loop(void *param)
{
	t_data	*data;

	data = (t_data *)param;
	handle_movement(data);
	update_enemies(data);
	render_frame(data);
	return (0);
}

static void	setup_mission_params(t_data *data)
{
	printf("\n--- CUB3D TACTICAL MISSION SETUP ---\n");
	printf("Target Enemies to Spawn: ");
	if (scanf("%d", &data->conf_enemy) != 1)
		data->conf_enemy = 3;
	printf("Target Medkits to Spawn: ");
	if (scanf("%d", &data->conf_medkit) != 1)
		data->conf_medkit = 2;
	printf("Target Armor Plates to Spawn: ");
	if (scanf("%d", &data->conf_armor) != 1)
		data->conf_armor = 1;
	printf("Target Weapon Crates to Spawn: ");
	if (scanf("%d", &data->conf_weapon) != 1)
		data->conf_weapon = 1;
	printf("--- INITIALIZING ENGINE ---\n\n");
}

static void	setup_hooks(t_data *data)
{
	mlx_hook(data->win, 2, 0, &key_press, data);
	mlx_hook(data->win, 3, 0, &key_release, data);
	mlx_hook(data->win, 6, 0, &mouse_hook, data);
	mlx_hook(data->win, 17, 0, &close_hook_mlx, data);
	mlx_hook(data->win, 4, 0, &mouse_click_hook, data);
	mlx_hook(data->win, 5, 0, &mouse_release_hook, data);
	mlx_loop_hook(data->mlx, &main_loop, data);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
		error_exit("Usage: ./cub3D <map.cub>", NULL);
	init_data(&data);
	if (parse_cub(argv[1], &data) != 0)
		error_exit("Failed to parse map", &data);
	setup_mission_params(&data);
	init_starting_entities(&data);
	if (init_mlx_module(&data) != 0)
		error_exit("Failed to initialize MiniLibX", &data);
	if (setup_textures(&data) != 0)
		error_exit("Failed to load textures", &data);
	setup_hooks(&data);
	mlx_loop(data.mlx);
	return (0);
}

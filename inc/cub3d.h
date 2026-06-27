/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hko-ko <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 12:00:00 by hko-ko            #+#    #+#             */
/*   Updated: 2026/04/12 16:30:00 by hko-ko           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../mlx/mlx.h"
# include "keys.h"
# include "../libft/libft.h"
# include "../gnl3/get_next_line.h"
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <unistd.h>
# include <errno.h>
# include <string.h>

# define WIN_WIDTH 1280
# define WIN_HEIGHT 720
# define TEX_WIDTH 64
# define TEX_HEIGHT 64

/* --- Data Structures --- */

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	double	move_speed;
	double	rot_speed;
}	t_player;

typedef struct s_sprite
{
	int				id;
	double			x;
	double			y;
	t_img			*tex;
	int				is_alive;
	int				type;
	double			dist;
	double			health;
}	t_sprite;

typedef struct s_data
{
	void			*mlx;
	void			*win;
	t_img			canvas;
	t_img			ui_img;
	t_img			weapon_tex[4];
	t_img			robot_tex;
	t_img			medkit_tex;
	t_img			armor_tex;
	t_img			weapon_crate_tex;
	t_img			tex[5];
	char			**map;
	int				map_width;
	int				map_height;
	char			*no_path;
	char			*so_path;
	char			*we_path;
	char			*ea_path;
	int				floor_color;
	int				ceil_color;
	t_player		player;
	double			prev_mouse_x;
	int				hud_ammo;
	int				hud_hp;
	int				hud_armor;
	double			spawn_timer;
	int				has_pickup;
	int				weapons_owned[4];
	int				show_inventory;
	int				is_shooting;
	int				is_firing;
	double			spin_timer;
	int				is_ads;
	int				conf_enemy;
	int				conf_medkit;
	int				conf_armor;
	int				conf_weapon;
	int				curr_weapon;
	double			z_buffer[WIN_WIDTH];
	t_sprite		sprites[100];
	int				sprite_count;
	int				mouse_hidden;
	int				move_forward;
	int				move_back;
	int				move_left;
	int				move_right;
	int				rotate_left;
	int				rotate_right;
	double			hit_timer;
	int				is_dead;
}	t_data;

typedef struct s_ray
{
	double	camera_x;
	double	ray_dir_x;
	double	ray_dir_y;
	int		map_x;
	int		map_y;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	perp_wall_dist;
	int		step_x;
	int		step_y;
	int		hit;
	int		hit_type;
	int		side;
	int		line_height;
	int		draw_start;
	int		draw_end;
}	t_ray;

/* Prototypes - Core Engine */
int				render_frame(void *param);
void			error_exit(char *msg, t_data *data);
int				close_hook_mlx(void *param);

/* Initialization & Parsing */
void			init_data(t_data *data);
void			init_player_stats(t_data *data);
void			init_starting_entities(t_data *data);
int				parse_cub(char *file, t_data *data);
void			parse_identifier(char *line, t_data *data);
int				parse_color(char *str);
int				is_empty_line(char *line);
int				init_mlx_module(t_data *data);
int				setup_textures(t_data *data);
t_img			load_texture_xpm(t_data *data, char *path);
int				validate_map(char **map, t_data *data);

/* Rendering - 3D Engine */
void			draw_floor_ceiling(t_data *data);
void			draw_vertical_line(t_data *data, int x, t_ray *ray);
void			render_sprites(t_data *data);
void			draw_sprite_stripe(t_data *data, t_sprite *s, int stripe,
					int s_h);
void			init_ray(t_ray *ray, t_data *data, int x);
void			calc_step(t_ray *ray, t_data *data);
void			perform_dda(t_ray *ray, t_data *data);
void			calc_line(t_ray *ray);

/* Rendering - Logic & Utils */
void			my_mlx_pixel_put(t_img *img, int x, int y, int color);
void			draw_rectangle(t_img *img, int d[4], int color);
void			render_fx(t_data *data);
void			handle_combat_state(t_data *data);

/* Rendering - HUD & Minimap */
void			draw_hud(t_data *data);
void			draw_bars(t_data *data);
void			draw_spawner_bar(t_data *data);
void			draw_weapon_view(t_data *data);
void			draw_inventory_view(t_data *data);
void			draw_minimap(t_data *data);
void			draw_minimap_entities(t_data *data, int size);
void			draw_player_icon(t_data *data, int size);
void			draw_ads_ring(t_data *data);

/* Input & Hooks */
int				key_press(int keycode, void *param);
int				key_release(int keycode, void *param);
int				mouse_hook(int x, int y, void *param);
int				mouse_click_hook(int button, int x, int y, void *param);
int				mouse_release_hook(int button, int x, int y, void *param);
void			handle_movement(t_data *data);
void			rotate_player(t_data *data, double angle);
void			toggle_ads(t_data *data, int enable);

/* Combat & AI Logic */
int				fire_weapon(t_data *data);
void			handle_sprite_interactions(t_data *data);
void			handle_energy_drain(t_data *data);
void			shoot_at_enemies(t_data *data, double dmg);
void			update_spawner(t_data *data);
void			update_enemies(t_data *data);
void			deploy_supply_drop(t_data *data, int rx, int ry);

#endif

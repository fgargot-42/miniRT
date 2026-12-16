/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 22:44:49 by fgargot           #+#    #+#             */
/*   Updated: 2026/12/16 23:24:16 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT_bonus.h"
#include <SDL2/SDL_scancode.h>

static void	window_hook(int event, void *param)
{
	mlx_context	mlx;

	mlx = (mlx_context)param;
	if (event == 0)
		mlx_loop_end(mlx);
}

static void	move_camera(int scancode, t_data *data)
{
	static t_vec3	w_up = (t_vec3){{0, 1, 0}};
	t_object		*cam;
	t_vec3			fwd;
	t_vec3			right;
	double			scale;

	cam = data->scene->cam;
	scale = MOVE_STEP * (1 + 9 * (data->shift_hold)) / (1 + 9 * (data->ctrl_hold));
	fwd = vec3_normalize(vec_reverse_matrix((t_vec3){{0, 0, 1}},
				cam->props.transform_axis));
	right = vec3_normalize(vec3_cross(fwd, w_up));
	if (scancode == 26)
		cam->position = vec3_add(cam->position, vec3_scale(fwd, scale));
	else if (scancode == 22)
		cam->position = vec3_add(cam->position, vec3_scale(fwd, -scale));
	else if (scancode == 4)
		cam->position = vec3_add(cam->position, vec3_scale(right, -scale));
	else if (scancode == 7)
		cam->position = vec3_add(cam->position, vec3_scale(right, scale));
	else if (scancode == SDL_SCANCODE_E)
		cam->position = vec3_add(cam->position, vec3_scale(w_up, scale));
	else if (scancode == SDL_SCANCODE_Q)
		cam->position = vec3_add(cam->position, vec3_scale(w_up, -scale));
	else
		return ;
	draw(data);
}

static void	update_control_state(int scancode, t_data *data)
{
	if (scancode == SDL_SCANCODE_TAB)
		data->show_hud = !data->show_hud;
	else if (scancode == 45 && data->scene->bvh_display_level > -1)
		data->scene->bvh_display_level--;
	else if (scancode == 46 && data->scene->bvh_display_level < BVH_DEPTH)
		data->scene->bvh_display_level++;
	else if (scancode == SDL_SCANCODE_T)
		data->scene->transparency = !data->scene->transparency;
	else if (scancode == SDL_SCANCODE_G)
		data->scene->specular = !data->scene->specular;
	else if (scancode == SDL_SCANCODE_B)
		data->scene->bump = !data->scene->bump;
	else if (scancode == SDL_SCANCODE_Y)
		data->scene->anti_aliasing = !data->scene->anti_aliasing;
	else if (scancode == SDL_SCANCODE_LSHIFT)
		data->shift_hold = true;
	else if (scancode == SDL_SCANCODE_LCTRL)
		data->ctrl_hold = true;
	else
		return ;
	draw(data);
}

static void	key_hook_down(int scancode, void *param)
{
	t_data	*data;

	data = (t_data *)param;
	if (scancode == SDL_SCANCODE_ESCAPE)
	{
		mlx_loop_end(data->mlx);
		return ;
	}
	move_camera(scancode, data);
	update_control_state(scancode, data);
}

static void	key_hook_up(int scancode, void *param)
{
	t_data	*data;
	
	data = (t_data *)param;
	if (scancode == SDL_SCANCODE_LSHIFT)
		data->shift_hold = false;
	else if (scancode == SDL_SCANCODE_LCTRL)
		data->ctrl_hold = false;
}

void	attach_hooks(t_data *data)
{
	mlx_on_event(data->mlx, data->win, MLX_WINDOW_EVENT, window_hook,
		data->mlx);
	mlx_on_event(data->mlx, data->win, MLX_KEYDOWN, key_hook_down, data);
	mlx_on_event(data->mlx, data->win, MLX_KEYUP, key_hook_up, data);
	mlx_on_event(data->mlx, data->win, MLX_MOUSEDOWN, mouse_down_hook, data);
	mlx_on_event(data->mlx, data->win, MLX_MOUSEUP, mouse_up_hook, data);
	mlx_on_event(data->mlx, data->win, MLX_MOUSEWHEEL, mouse_wheel_hook, data);
	mlx_add_loop_hook(data->mlx, editor_loop, data);
}

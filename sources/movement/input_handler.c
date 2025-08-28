/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:36:23 by fguillet          #+#    #+#             */
/*   Updated: 2024/08/13 17:08:31 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	ft_mouse_hook(t_data *data)
{
	int	x;
	int	y;

	mlx_mouse_get_pos(data->mlx, data->win, &x, &y);
	if (x >= WIN_WIDTH - 50)
		data->player.rotate = 2;
	else if (x > WIN_WIDTH / 10 + WIN_WIDTH / 2)
		data->player.rotate = 1;
	else if (x > -(WIN_WIDTH / 10) + WIN_WIDTH / 2 && x < 200 + WIN_WIDTH / 2)
		data->player.rotate = 0;
	else if (x <= 50)
		data->player.rotate = -2;
	else if (x < -(WIN_WIDTH / 10) + WIN_WIDTH / 2)
		data->player.rotate = -1;
	(void)y;
	return (0);
}

static int	key_press_handler(int key, t_data *data)
{
	if (key == XK_Escape)
		quit_cub3d(data);
	else if (key == XK_Left)
		data->player.rotate -= 1;
	else if (key == XK_Right)
		data->player.rotate += 1;
	else if (key == XK_w)
		data->player.move_y = 1;
	else if (key == XK_a)
		data->player.move_x = -1;
	else if (key == XK_s)
		data->player.move_y = -1;
	else if (key == XK_d)
		data->player.move_x = 1;
	else if (key == XK_KP_Add)
	{
		data->player.plane_x *= 1.02;
		data->player.plane_y *= 1.02;
	}
	else if (key == XK_KP_Subtract)
	{
		data->player.plane_x *= 0.98;
		data->player.plane_y *= 0.98;
	}
	return (0);
}

static int	key_release_handler(int key, t_data *data)
{
	if (key == XK_Escape)
		quit_cub3d(data);
	else if (key == XK_w && data->player.move_y == 1)
		data->player.move_y = 0;
	else if (key == XK_s && data->player.move_y == -1)
		data->player.move_y = 0;
	else if (key == XK_a && data->player.move_x == -1)
		data->player.move_x += 1;
	else if (key == XK_d && data->player.move_x == 1)
		data->player.move_x -= 1;
	else if (key == XK_Left && data->player.rotate <= 1)
		data->player.rotate = 0;
	else if (key == XK_Right && data->player.rotate >= -1)
		data->player.rotate = 0;
	return (0);
}

void	listen_for_input(t_data *data)
{
	mlx_hook(data->win, ClientMessage, NoEventMask, quit_cub3d, data);
	mlx_hook(data->win, KeyPress, KeyPressMask, key_press_handler, data);
	mlx_hook(data->win, KeyRelease, KeyReleaseMask, key_release_handler, data);
}

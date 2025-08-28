/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_color_textures.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tremy <tremy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 17:34:06 by fguillet          #+#    #+#             */
/*   Updated: 2024/08/20 12:55:40 by tremy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	only_digits(char *str)
{
	int	i;

	i = 0;
	while (str[i] == 9 || (str[i] >= 11 && str[i] <= 13) || str[i] == 32)
		i++;
	if (str[i] == '\0' || str[i] == '\n')
		return (false);
	while (str[i] && str[i] != '\n')
	{
		if (!(str[i] == 9 || (str[i] >= 11 && str[i] <= 13) || str[i] == 32))
		{
			if (ft_isdigit(str[i]) == 0)
				return (false);
		}
		i++;
	}
	return (true);
}

static int	*copy_into_rgb_array(char **rgb_to_convert, int *rgb)
{
	int	i;

	i = 0;
	while (rgb_to_convert[i])
	{
		rgb[i] = ft_atoi(rgb_to_convert[i]);
		if (rgb[i] < 0 || only_digits(rgb_to_convert[i]) == false)
		{
			free_tab((void **)rgb_to_convert);
			free(rgb);
			return (0);
		}
		i++;
	}
	free_tab((void **)rgb_to_convert);
	return (rgb);
}

static int	*set_rgb_colors(char *line)
{
	char	**rgb_to_convert;
	int		*rgb;
	int		count;

	rgb_to_convert = ft_split(line, ',');
	count = 0;
	while (rgb_to_convert[count])
		count++;
	if (count != 3)
	{
		free_tab((void **)rgb_to_convert);
		return (0);
	}
	rgb = malloc(sizeof(int) * 3);
	if (!rgb)
	{
		err_msg(NULL, ERR_MALLOC, 0);
		return (0);
	}
	return (copy_into_rgb_array(rgb_to_convert, rgb));
}

int	fill_color_textures(t_texinfo *textures, char *line)
{
	int	j;

	j = 1;
	if (line[1] && ft_isprint(line[1]))
		return (ERR);
	if (!textures->ceiling && line[0] == 'C')
	{
		while (line[j] && (line[j] == ' ' || line[j] == '\t'))
			j++;
		textures->ceiling = set_rgb_colors(line + j);
		if (textures->ceiling == 0)
			return (ERR);
	}
	else if (!textures->floor && line[0] == 'F')
	{
		while (line[j] && (line[j] == ' ' || line[j] == '\t'))
			j++;
		textures->floor = set_rgb_colors(line + j);
		if (textures->floor == 0)
			return (ERR);
	}
	else
		return (ERR);
	return (SUCCESS);
}

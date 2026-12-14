/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mat_parser_file_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 20:06:11 by fgargot           #+#    #+#             */
/*   Updated: 2026/12/14 17:22:51 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "material_bonus.h"
#include "parser_bonus.h"
#include "miniRT_bonus.h"

static int	check_mtl_is_loaded(char *mtl_path, t_object_model *obj)
{
	size_t	i;
	t_array	mtl_files;

	i = 0;
	mtl_files = *obj->materials;
	while (i < mtl_files.len)
	{
		if (!ft_strcmp(((t_mtl_file *)mtl_files.array[i])->filepath, mtl_path))
			return (1);
		i++;
	}
	return (0);
}

static char	*get_mtl_file_path(char *obj_path, char *mtl_file)
{
	char *mtl_path;

	while (*mtl_file && *mtl_file != ' ')
		mtl_file++;
	if (*mtl_file)
		mtl_file++;
	if (mtl_file[0] == '/')
		mtl_path = ft_strdup(mtl_file);
	else
		mtl_path = ft_strjoin(obj_path, mtl_file);
	return (mtl_path);
}

int	load_mtl_file(char *mtl_file, t_object_model *obj, t_parser_ctx *mtl_ctx)
{
	int				status;
	char			*mtl_path;

	mtl_path = get_mtl_file_path(mtl_ctx->rt_path, mtl_file);
	if (!mtl_path)
		return (0);
	status = check_mtl_is_loaded(mtl_path, obj);
	if (!status)
	{
		printf("Loading: %s\n", mtl_path);
		mtl_ctx->fd = open_file_read(mtl_path, "mtl");
		if (mtl_ctx->fd < 0)
		{
			free(mtl_path);
			return (0);
		}
	}
	obj->mtl_file_path = mtl_path;
	return (status + 1);
}

t_array	*find_mtl_array(t_object_model *obj)
{
	size_t	i;
	t_array	mtl_files;

	i = 0;
	mtl_files = *obj->materials;
	while (i < mtl_files.len)
	{
		if (!ft_strcmp(((t_mtl_file *)mtl_files.array[i])->filepath,
					obj->mtl_file_path))
			return (&((t_mtl_file *)mtl_files.array[i])->material_array);
		i++;
	}
	return (NULL);
}

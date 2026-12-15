/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mat_parser_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/12 22:38:22 by fgargot           #+#    #+#             */
/*   Updated: 2026/12/15 21:23:38 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "material_bonus.h"
#include "parser_bonus.h"
#include "miniRT_bonus.h"
#include <unistd.h>

int			load_mtl_file(char *mtl_file, t_object_model *obj,
				t_parser_ctx *mtl_ctx);
int			parse_material_line(char *line, t_array *materials,
				t_parser_ctx *ctx);

t_mtl_file	*new_mtl_file(char *filepath)
{
	t_mtl_file	*mtl_file;

	mtl_file = ft_calloc(1, sizeof(t_mtl_file));
	if (!mtl_file)
		return (NULL);
	mtl_file->filepath = filepath;
	mtl_file->material_array = ft_arraynew();
	return (mtl_file);
}

void	free_mtl_file(void *mtl_file)
{
	free(((t_mtl_file *)mtl_file)->filepath);
	ft_arrayclear(&((t_mtl_file *)mtl_file)->material_array, NULL);
	ft_bzero(mtl_file, sizeof(t_mtl_file));
	free(mtl_file);
}

static int	material_parse_loop(t_object_model *obj, t_parser_ctx *ctx)
{
	int			status;
	char		*line;
	t_mtl_file	*mtl_file;

	mtl_file = new_mtl_file(obj->mtl_file_path);
	if (!mtl_file)
		return (0);
	line = get_next_line(ctx->fd);
	status = 1;
	while (line && status)
	{
		status = parse_material_line(line, &mtl_file->material_array, ctx);
		free(line);
		line = get_next_line(ctx->fd);
		ctx->line_nb++;
	}
	if (status)
	{
		ft_arrayadd_back(obj->materials, mtl_file, free_mtl_file);
		apply_illum(ctx->mat_parse);
	}
	else
	{
		clear_gnl(ctx->fd, line);
		free_mtl_file(mtl_file);
	}
	return (status);
}

int	import_materials(char *mtl_file, t_object_model	*obj, char *obj_path,
	t_parser_ctx *obj_ctx)
{
	int				status;
	t_parser_ctx	mtl_ctx;

	ft_bzero(&mtl_ctx, sizeof(t_parser_ctx));
	mtl_ctx.line_nb = 1;
	mtl_ctx.mlx = obj_ctx->mlx;
	mtl_ctx.rt_path = obj_path;
	status = load_mtl_file(mtl_file, obj, &mtl_ctx);
	if (status == 1)
	{
		status = material_parse_loop(obj, &mtl_ctx);
		close(mtl_ctx.fd);
	}
	return (status != 0);
}

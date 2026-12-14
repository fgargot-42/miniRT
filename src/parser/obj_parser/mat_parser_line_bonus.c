/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mat_parser_line_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 21:57:08 by fgargot           #+#    #+#             */
/*   Updated: 2026/12/14 17:29:02 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "material_bonus.h"
#include "parser_bonus.h"
#include "miniRT_bonus.h"

static int	get_material_element_index(char *mat_elem)
{
	unsigned long		i;
	size_t				j;
	static const char	*el_mat[] = {
		"Ns", "Ka", "Kd", "Ks", "Ni", "d", "illum"};
	static const int	mat_size = sizeof(el_mat) / sizeof(char *);

	i = 0;
	j = 0;
	while (ft_iswhitespace(*mat_elem))
		mat_elem++;
	while (mat_elem[j] && !ft_iswhitespace(mat_elem[j]))
		j++;
	while (i < mat_size)
	{
		if (!strncmp_case_i(mat_elem, (char *)el_mat[i], j))
			break ;
		i++;
	}
	if (i >= mat_size)
		return (-1);
	return (i);
}

static int	open_material_texture(char *line, t_material *mat,
	t_parser_ctx *ctx)
{
	int			status;
	char		**split;
	const char	whitespaces[] = {9, 10, 11, 12, 13, ' ', '\0'};

	status = 1;
	line = ft_strtrim(line, whitespaces);
	split = ft_split_by_whitespace(line);
	free(line);
	if (!split)
		return (0);
	if (check_array_size(split, 2, "mtl_texture", ctx->line_nb))
	{
		free_str_array(split);
		return (0);
	}
	if (!strncmp_case_i(split[0], "map_Kd", 7))
		status &= parse_mat_tex(split, &mat->color_tex, ctx, split[0]);
	if (!strncmp_case_i(split[0], "map_Bump", 9))
		status &= parse_mat_tex(split, &mat->normal_tex, ctx, split[0]);
	if (!strncmp_case_i(split[0], "map_Ks", 7))
		status &= parse_mat_tex(split, &mat->spec_tex, ctx, split[0]);
	if (!strncmp_case_i(split[0], "map_d", 6))
		status &= parse_mat_tex(split, &mat->mask_tex, ctx, split[0]);
	free_str_array(split);
	return (status);
}

static void	remove_ending_new_line(char *s)
{
	if (!s)
		return ;
	if (s[ft_strlen(s) - 1] == '\n')
		s[ft_strlen(s) - 1] = '\0';
}

int	parse_material_line(char *line, t_array *materials, t_parser_ctx *ctx)
{
	int								status;
	int								index;
	static const t_obj_parser_fc	parse_elem[] = { parse_mat_exponent,
		parse_mat_ambient, parse_mat_diffuse, parse_mat_specular,
		parse_mat_density, parse_mat_opacity, parse_mat_illum};

	remove_ending_new_line(line);
 	if (!line[0] || line[0] == '#')
		return (1);
	if (!ft_strncmp(line, "newmtl", 6))
	{
		apply_illum(ctx->mat_parse);
		status = parse_new_material(line, materials, &ctx->mat_parse);
		if (!status)
			ft_dprintf(2, "Error:\nCould not get material name\n\t%s\n", line);
		return (status);
	}
	index = get_material_element_index(line);
	if (index != -1)
		status = parse_elem[index](line, ctx->mat_parse, ctx->line_nb);
	else
		status = open_material_texture(line, ctx->mat_parse, ctx);
	if (!status)
		ft_dprintf(2, "Error:\nCould not get material data\n\t%s\n", line);
	return (status);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_render_dist_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 23:44:03 by fgargot           #+#    #+#             */
/*   Updated: 2026/12/16 23:57:33 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT_bonus.h"
#include "parser_bonus.h"
#include "libft.h"

int	parse_render_dist(char *line, t_parser_ctx *ctx)
{
	int			parse_result;
	char		**line_split;
	const char	sep[] = {9, 10, 11, 12, 13, ' ', '\0'};

	parse_result = 1;
	line_split = rt_parser_split(line, sep);
	if (!line_split)
		return (0);
	if (check_array_size(line_split, 2, "render distance", ctx->line_nb))
	{
		free(line_split);
		return (0);
	}
	parse_result = parse_double(line_split[1], &ctx->data->render_distance,
			"render distance", ctx->line_nb);
	free(line_split);
	if (!parse_result)
		return (0);
	return (1);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   material_bonus.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgargot <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 20:27:33 by fgargot           #+#    #+#             */
/*   Updated: 2026/12/12 23:13:14 by fgargot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MATERIAL_BONUS_H
# define MATERIAL_BONUS_H

# include "veclib.h"
# include "mlx.h"
# include "libft.h"
# include "libft_array.h"

typedef struct s_parser_ctx	t_parser_ctx;

typedef union u_uv_texture
{
	struct
	{
		t_vec2	tex_a;
		t_vec2	tex_b;
		t_vec2	tex_c;
	};
	t_vec2	origin;
}	t_uv_texture;

typedef struct s_texture
{
	int			width;
	int			height;
	mlx_image	data;
	mlx_context	mlx;
	t_vec3		scale;
}	t_texture;

typedef struct s_material
{
	char		*name;
	int			illum;
	t_vec3		diff_color;
	t_texture	*color_tex;
	t_texture	*normal_tex;
	t_texture	*spec_tex;
	t_texture	*mask_tex;
	double		density;
	double		specular;
	double		shininess;
	double		opacity;
	double		reflectance;
}	t_material;


typedef int					(*t_obj_parser_fc)(char *, t_material *, int);

t_texture	*new_texture(void);
bool		load_texture(char *path, t_texture *tex, mlx_context mlx);
void		destroy_texture(t_texture **t);

t_material	*new_material(char *name);
void		destroy_material(void *o);

int			parse_new_material(char *line, t_array *materials,
				void *mat);
int			parse_mat_exponent(char *line, t_material *mat, int line_nb);
int			parse_mat_ambient(char *line, t_material *mat, int line_nb);
int			parse_mat_diffuse(char *line, t_material *mat, int line_nb);
int			parse_mat_specular(char *line, t_material *mat, int line_nb);
int			parse_mat_density(char *line, t_material *mat, int line_nb);
int			parse_mat_opacity(char *line, t_material *mat, int line_nb);
int			parse_mat_illum(char *line, t_material *mat, int line_nb);
int			parse_mat_tex(char **split, t_texture **tex, t_parser_ctx *ctx,
				char *param);

#endif // MATERIAL_BONUS_H

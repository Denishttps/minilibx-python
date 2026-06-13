#include "mlx.h"
#include "mlx_wrapper.h"
#include <stdlib.h>
#include <string.h>

/* ═══════════════════════════════════════════════════════════════
   CORE
   ═══════════════════════════════════════════════════════════════ */

t_mlx_ptr	wrap_mlx_init(void)
{
	return (mlx_init());
}

t_win_ptr	wrap_mlx_new_window(t_mlx_ptr mlx, int w, int h, char *title)
{
	return (mlx_new_window(mlx, w, h, title));
}

void	wrap_mlx_destroy_window(t_mlx_ptr mlx, t_win_ptr win)
{
	mlx_destroy_window(mlx, win);
}

void	wrap_mlx_destroy_display(t_mlx_ptr mlx)
{
	mlx_destroy_display(mlx);
	free(mlx);
}

/* ═══════════════════════════════════════════════════════════════
   IMAGE
   ═══════════════════════════════════════════════════════════════ */

t_img_info	wrap_mlx_new_image(t_mlx_ptr mlx, int w, int h)
{
	t_img_info	info;

	info.img = mlx_new_image(mlx, w, h);
	if (!info.img)
	{
		memset(&info, 0, sizeof(info));
		return (info);
	}
	info.addr = mlx_get_data_addr(
		info.img,
		&info.bits_per_pixel,
		&info.line_length,
		&info.endian
	);
	return (info);
}

void	wrap_mlx_destroy_image(t_mlx_ptr mlx, t_img_ptr img)
{
	mlx_destroy_image(mlx, img);
}

void	wrap_mlx_put_image_to_window(t_mlx_ptr mlx, t_win_ptr win,
			t_img_ptr img, int x, int y)
{
	mlx_put_image_to_window(mlx, win, img, x, y);
}

/* ═══════════════════════════════════════════════════════════════
   PIXEL HELPERS  (direct buffer access — fast, no X11 roundtrip)
   ═══════════════════════════════════════════════════════════════ */

void	wrap_img_pixel_put(t_img_info *info, int x, int y, int color)
{
	char	*dst;

	if (!info || !info->addr)
		return ;
	dst = info->addr
		+ (y * info->line_length)
		+ (x * (info->bits_per_pixel / 8));
	*(unsigned int *)dst = (unsigned int)color;
}

int		wrap_img_pixel_get(t_img_info *info, int x, int y)
{
	char	*src;

	if (!info || !info->addr)
		return (0);
	src = info->addr
		+ (y * info->line_length)
		+ (x * (info->bits_per_pixel / 8));
	return ((int)*(unsigned int *)src);
}

void	wrap_img_clear(t_img_info *info, int color)
{
	int		total_bytes;
	int		bpp;
	char	*p;
	char	*end;

	if (!info || !info->addr)
		return ;
	bpp = info->bits_per_pixel / 8;
	total_bytes = info->line_length * (info->line_length / bpp); /* approx */
	p   = info->addr;
	end = p + total_bytes;
	while (p < end)
	{
		*(unsigned int *)p = (unsigned int)color;
		p += bpp;
	}
}

/* ═══════════════════════════════════════════════════════════════
   DIRECT WINDOW DRAWING  (slow — prefer image buffer)
   ═══════════════════════════════════════════════════════════════ */

void	wrap_mlx_pixel_put(t_mlx_ptr mlx, t_win_ptr win,
			int x, int y, int color)
{
	mlx_pixel_put(mlx, win, x, y, color);
}

void	wrap_mlx_string_put(t_mlx_ptr mlx, t_win_ptr win,
			int x, int y, int color, char *str)
{
	mlx_string_put(mlx, win, x, y, color, str);
}

/* ═══════════════════════════════════════════════════════════════
   HOOKS
   ═══════════════════════════════════════════════════════════════ */

void	wrap_mlx_key_hook(t_win_ptr win, t_key_cb cb, void *param)
{
	mlx_key_hook(win, cb, param);
}

void	wrap_mlx_mouse_hook(t_win_ptr win, t_mouse_cb cb, void *param)
{
	mlx_mouse_hook(win, cb, param);
}

/*
 * Generic hook — used for KeyPress/KeyRelease/DestroyNotify/etc.
 * event and mask are X11 event constants.
 */
void	wrap_mlx_hook(t_win_ptr win, int event, int mask,
			int (*cb)(), void *param)
{
	mlx_hook(win, event, mask, cb, param);
}

void	wrap_mlx_loop_hook(t_mlx_ptr mlx, t_loop_cb cb, void *param)
{
	mlx_loop_hook(mlx, cb, param);
}

/* ═══════════════════════════════════════════════════════════════
   LOOP
   ═══════════════════════════════════════════════════════════════ */

void	wrap_mlx_loop(t_mlx_ptr mlx)
{
	mlx_loop(mlx);
}

void	wrap_mlx_loop_end(t_mlx_ptr mlx)
{
	mlx_loop_end(mlx);
}

/* ═══════════════════════════════════════════════════════════════
   MOUSE CONTROL  (mlx_linux extension)
   ═══════════════════════════════════════════════════════════════ */

int		wrap_mlx_mouse_hide(t_mlx_ptr mlx, t_win_ptr win)
{
	return (mlx_mouse_hide(mlx, win));
}

int		wrap_mlx_mouse_show(t_mlx_ptr mlx, t_win_ptr win)
{
	return (mlx_mouse_show(mlx, win));
}

int		wrap_mlx_mouse_get_pos(t_mlx_ptr mlx, t_win_ptr win, int *x, int *y)
{
	return (mlx_mouse_get_pos(mlx, win, x, y));
}

int		wrap_mlx_mouse_move(t_mlx_ptr mlx, t_win_ptr win, int x, int y)
{
	return (mlx_mouse_move(mlx, win, x, y));
}

#ifndef MLX_WRAPPER_H
# define MLX_WRAPPER_H

# include <stdint.h>

/* ─── Opaque handles ──────────────────────────────────────────── */
typedef void *t_mlx_ptr;
typedef void *t_win_ptr;
typedef void *t_img_ptr;

/* ─── Image info returned to Python ──────────────────────────── */
typedef struct s_img_info
{
	t_img_ptr	img;
	char		*addr;       /* raw pixel buffer                    */
	int			bits_per_pixel;
	int			line_length;
	int			endian;
}	t_img_info;

/* ─── Event callback types ───────────────────────────────────── */
/*  Python side stores a ctypes function pointer of this type    */
typedef int (*t_key_cb)(int keycode, void *param);
typedef int (*t_mouse_cb)(int button, int x, int y, void *param);
typedef int (*t_loop_cb)(void *param);
typedef int (*t_destroy_cb)(void *param);

/* ─── Core ───────────────────────────────────────────────────── */
t_mlx_ptr	wrap_mlx_init(void);
t_win_ptr	wrap_mlx_new_window(t_mlx_ptr mlx, int w, int h, char *title);
void		wrap_mlx_destroy_window(t_mlx_ptr mlx, t_win_ptr win);
void		wrap_mlx_destroy_display(t_mlx_ptr mlx);

/* ─── Image ──────────────────────────────────────────────────── */
t_img_info	wrap_mlx_new_image(t_mlx_ptr mlx, int w, int h);
void		wrap_mlx_destroy_image(t_mlx_ptr mlx, t_img_ptr img);
void		wrap_mlx_put_image_to_window(t_mlx_ptr mlx, t_win_ptr win,
				t_img_ptr img, int x, int y);

/* ─── Pixel helpers ──────────────────────────────────────────── */
/* Write one pixel directly into the image buffer (no mlx call)  */
void		wrap_img_pixel_put(t_img_info *info, int x, int y, int color);
/* Read one pixel from the image buffer                          */
int			wrap_img_pixel_get(t_img_info *info, int x, int y);
/* Clear entire image to one color                               */
void		wrap_img_clear(t_img_info *info, int color);

/* ─── String / pixel drawing ─────────────────────────────────── */
void		wrap_mlx_pixel_put(t_mlx_ptr mlx, t_win_ptr win,
				int x, int y, int color);
void		wrap_mlx_string_put(t_mlx_ptr mlx, t_win_ptr win,
				int x, int y, int color, char *str);

/* ─── Hooks ──────────────────────────────────────────────────── */
void		wrap_mlx_key_hook(t_win_ptr win, t_key_cb cb, void *param);
void		wrap_mlx_mouse_hook(t_win_ptr win, t_mouse_cb cb, void *param);
void		wrap_mlx_hook(t_win_ptr win, int event, int mask,
				int (*cb)(), void *param);
void		wrap_mlx_loop_hook(t_mlx_ptr mlx, t_loop_cb cb, void *param);

/* ─── Loop ───────────────────────────────────────────────────── */
void		wrap_mlx_loop(t_mlx_ptr mlx);
void		wrap_mlx_loop_end(t_mlx_ptr mlx);

/* ─── Mouse control ──────────────────────────────────────────── */
int			wrap_mlx_mouse_hide(t_mlx_ptr mlx, t_win_ptr win);
int			wrap_mlx_mouse_show(t_mlx_ptr mlx, t_win_ptr win);
int			wrap_mlx_mouse_get_pos(t_mlx_ptr mlx, t_win_ptr win,
				int *x, int *y);
int			wrap_mlx_mouse_move(t_mlx_ptr mlx, t_win_ptr win, int x, int y);

#endif

#include "fnt.h"
#include "g3d.h"

#include <math.h>
#include <stdlib.h>

#include "poc-common.shd.h"

#define SCR_RES 300

static g3d_buffer_t   * g_buf_glb;
static g3d_buffer_t   * g_buf_txt;
static g3d_buffer_t   * g_buf_txt_glb;
static g3d_sampler_t  * g_smp_ofs;
static g3d_texture_t  * g_txt_ofs;
static g3d_pipeline_t * g_ppl_sdf;
static g3d_pipeline_t * g_ppl_scr;

static sdf_glb_t g_glb;

static int g_txt_len = 0;
static int g_buf_txt_loaded = 0;

static sdf_ins_t _fnt_buffer[1024];
static unsigned _fnt_str_w;
static unsigned _fnt_str_h;
static void _fnt_draw(void * ptr, int x1, int y1, int x2, int y2) {
  if (g_txt_len == 1024) return;

  fnt_metrics_t * m = ptr;
  int x = -m->min_x + 20;
  int y = -m->min_y + 20;

  _fnt_buffer[g_txt_len++] = (sdf_ins_t) { { x1 + x, y1 + y }, { x2 + x, y2 + y } };
}
static void _fnt_layout(const char * str) {
  fnt_metrics_t m = {0};
  fnt_metrics(&m, str, 1024);

  _fnt_str_w = m.max_x - m.min_x + 40;
  _fnt_str_h = m.max_y - m.min_y + 40;

  fnt_pen_t p;
  fnt_pen_new(&p, _fnt_draw, &m);
  fnt_layout(&p, str, 1024);
}

int g3d_init(const g3d_init_t * t) {
  _fnt_layout("Véi, isso funfou.");

  g_ppl_sdf = t->new_pipeline(t->ptr, "poc-sdf", 1, 0, 1);
  if (!g_ppl_sdf) return 1;

  g_ppl_scr = t->new_pipeline(t->ptr, "poc-scr", 1, 1, 0);
  if (!g_ppl_scr) return 1;

  g_buf_glb = t->new_buffer(t->ptr, sizeof(sdf_glb_t));
  g_buf_txt = t->new_buffer(t->ptr, sizeof(sdf_ins_t) * 1024);
  g_buf_txt_glb = t->new_buffer(t->ptr, sizeof(sdf_glb_t));

  g_txt_ofs = t->new_texture(t->ptr, 1024, 1024, 1);
  if (!g_txt_ofs) return 1;

  g_smp_ofs = t->new_sampler(t->ptr, 1);

  g_glb = (sdf_glb_t) { 0 };

  return 0;
}
void g3d_deinit(void) {
}

static int tmp = 0;
int g3d_frame(const g3d_frame_t * t) {
  if (!g_buf_txt_loaded) {
    sdf_glb_t txt_sz = { _fnt_str_w, _fnt_str_h };
    t->load_buffer(g_buf_txt_glb, &txt_sz, sizeof(sdf_glb_t));
    t->load_buffer(g_buf_txt, &_fnt_buffer, sizeof(sdf_ins_t) * g_txt_len);
    tmp = 0;
    g_buf_txt_loaded = 1;
  }

  t->load_buffer(g_buf_glb, &g_glb, sizeof(sdf_glb_t));

  if (tmp < g_txt_len * 5) tmp++;

  g3d_frame_render_t rnd;

  t->begin_target(t->ptr, g_txt_ofs);
  rnd = (g3d_frame_render_t) {
    .ptr       = t->ptr,
    .pipeline  = g_ppl_sdf,
    .buffers   = (g3d_buffer_t *[]) { g_buf_txt, g_buf_txt_glb, 0 },
    .samplers  = (g3d_sampler_t *[]) { 0 },
    .textures  = (g3d_texture_t *[]) { 0 },
    .instances = tmp / 5,
  };
  t->render(&rnd);
  t->end_target(t->ptr);

  t->begin_target(t->ptr, NULL);
  rnd = (g3d_frame_render_t) {
    .ptr       = t->ptr,
    .pipeline  = g_ppl_scr,
    .buffers   = (g3d_buffer_t *[]) { g_buf_glb, 0 },
    .samplers  = (g3d_sampler_t *[]) { g_smp_ofs, 0 },
    .textures  = (g3d_texture_t *[]) { g_txt_ofs, 0 },
    .instances = 1,
  };
  t->render(&rnd);
  t->end_target(t->ptr);

  return 0;
}

void g3d_resize(unsigned sw, unsigned sh) {
  float asp = (float)sw / (float)sh;
  g_glb.win_sz = (float2) { SCR_RES * asp, SCR_RES };
}

void g3d_mouse_move(int x, int y) {}
void g3d_mouse_down(int x, int y) {}
void g3d_mouse_up(int x, int y) {}
void g3d_mouse_cancel(int x, int y) {}

void g3d_key(g3d_key_t key, int down) {}

void g3d_scroll(float x, float y) {}

void g3d_zoom(float z) {}

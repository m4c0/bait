#include "poc-common.shd.h"

#if HLSL
StructuredBuffer<scr_glb_t> b0 : register(t0);

Texture2D<float4> t1 : register(t1);
SamplerState      s1 : register(s1);
#endif
#define B0 B(const device scr_glb_t * b0)
#define T1 B(texture2d<float> t1 [[texture(0)]]) B(sampler s1 [[sampler(0)]])

struct vs_out {
  float2 frag_pos LOC(0);
  float4 pos      POS;
};
struct fs_out {
  float4 colour TGT(0);
};

vertex vs_out vs_main(B0 uint vid VID, uint iid IID) {
  float2 fp = float2(vid & 1, (vid >> 1) & 1);
  float2 p = fp * 2 - 1;
  p.x *= b0[0].win_sz.y / b0[0].win_sz.x;

  vs_out res;
  res.frag_pos = fp;
  res.pos = float4(p * float2(1, -1), 0.0f, 1.0f);
  return res;
}

fragment fs_out fs_main(T1 vs_out vs IN) {
  float d = SMP(1, vs.frag_pos).r;

  float4 c = float4(0, 0.5, 0, 1);
  c = mix(c, float4(1, 1, 0, 1), smoothstep(0, 0.8, d));
  c = mix(c, float4(0, 0, 0.5, 1), step(0.8, d));
  c = mix(c, float4(1, 1, 1, 1), step(0.99, d));

  fs_out res;
  res.colour = c;
  return res;
}



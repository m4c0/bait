#include "poc-common.shd.h"

#if HLSL
StructuredBuffer<glb_t> b0 : register(t0);
StructuredBuffer<txt_t> b1 : register(t1);
#endif
#define B0 B(const device glb_t * b0)
#define B1 B(const device txt_t * b1)

struct vs_out {
  float2 frag_pos LOC(0);
  float4 aabb     LOC(1);
  float4 pos      POS;
};
struct fs_out {
  float4 colour TGT(0);
};

vertex vs_out vs_main(B0 uint vid VID, uint iid IID) {
  float2 fp = float2(vid & 1, (vid >> 1) & 1);

  const float r = 2;
  float2 p0 = b1[iid].a;
  float2 p1 = b1[iid].b;
  float2 aa = min(p0, p1) - 2;
  float2 bb = max(p0, p1) + 2;

  float2 p = mix(aa, bb, fp) / b0[0].win_sz;
  p = p * 2 - 1;

  vs_out res;
  res.frag_pos = fp;
  res.aabb = float4(p0, p1);
  res.pos = float4(p * float2(1, -1), 0.0f, 1.0f);
  return res;
}

fragment fs_out fs_main(vs_out vs IN) {
  float2 from = vs.aabb.xy;
  float2 to   = vs.aabb.zw;
  float2 p    = vs.frag_pos;

  float2 pa = p - from;
  float2 ba = to - from;
  float h = clamp(dot(pa, ba) / dot(ba, ba), 0, 1);
  float d = length(pa - ba * h);

  fs_out res;
  res.colour = float4(1, 1, 1, d);
  return res;
}

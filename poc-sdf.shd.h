#include "poc-common.shd.h"

#if HLSL
StructuredBuffer<sdf_ins_t> b0 : register(t0);
StructuredBuffer<sdf_glb_t> b1 : register(t1);
#endif
#define B0 B(const device sdf_ins_t * b0)
#define B1 B(const device sdf_glb_t * b1)

struct vs_out {
  float2 pp  LOC(0);
  float2 p0  LOC(1);
  float2 p1  LOC(2);
  float4 pos POS;
};
struct fs_out {
  float4 colour TGT(0);
};

vertex vs_out vs_main(B0 B1 uint vid VID, uint iid IID) {
  float2 fp = float2(vid & 1, (vid >> 1) & 1);

  const float r = 20;
  float2 p0 = b0[iid].a;
  float2 p1 = b0[iid].b;
  float2 aa = min(p0, p1) - r;
  float2 bb = max(p0, p1) + r;

  float2 pp = mix(aa, bb, fp);
  float2 p = (pp / b1[0].win_sz) * 2 - 1;

  vs_out res;
  res.p0 = p0;
  res.p1 = p1;
  res.pp = pp;
  res.pos = float4(p * float2(1, -1), 0.0f, 1.0f);
  return res;
}

fragment fs_out fs_main(vs_out vs IN) {
  float2 pa = vs.pp - vs.p0;
  float2 ba = vs.p1 - vs.p0;
  float h = clamp(dot(pa, ba) / dot(ba, ba), 0.f, 1.f);
  float d = length(pa - ba * h);

  d = smoothstep(20, 0, d);

  fs_out res;
  res.colour = float4(d, d, d, d);
  return res;
}

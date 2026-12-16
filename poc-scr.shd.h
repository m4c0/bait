#include "poc-common.shd.h"

#if HLSL
Texture2D<float4> t0 : register(t0);
SamplerState      s0 : register(s0);
#endif
#define T0 B(texture2d<float> t0 [[texture(0)]]) B(sampler s0 [[sampler(0)]])

struct vs_out {
  float2 frag_pos LOC(0);
  float4 pos      POS;
};
struct fs_out {
  float4 colour TGT(0);
};

vertex vs_out vs_main(uint vid VID, uint iid IID) {
  float2 fp = float2(vid & 1, (vid >> 1) & 1);
  float2 p = fp * 2 - 1;

  vs_out res;
  res.frag_pos = fp;
  res.pos = float4(p * float2(1, -1), 0.0f, 1.0f);
  return res;
}

fragment fs_out fs_main(T0 vs_out vs IN) {
  fs_out res;
  res.colour = mix(float4(0, 0.5, 0, 1), float4(1, 1, 0, 1), SMP(0, vs.frag_pos));
  return res;
}



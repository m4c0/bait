#include "poc-common.shd.h"

// #if HLSL
// StructuredBuffer<glb_t> b0 : register(t0);
// StructuredBuffer<txt_t> b1 : register(t1);
// #endif
// #define B0 B(const device glb_t * b0)
// #define B1 B(const device txt_t * b1)

struct vs_out {
  float4 pos POS;
};
struct fs_out {
  float4 colour TGT(0);
};

vertex vs_out vs_main(uint vid VID, uint iid IID) {
  float2 fp = float2(vid & 1, (vid >> 1) & 1);
  float2 p = fp * 2 - 1;

  vs_out res;
  res.pos = float4(p * float2(1, -1), 0.0f, 1.0f);
  return res;
}

fragment fs_out fs_main(vs_out vs IN) {
  fs_out res;
  res.colour = float4(1, 1, 1, 1);
  return res;
}



//Feature-sw_code:A1112S2S2A1112*-S2A1112*+S2A1112*-S2A1112*+A1112*+S2S2A1112*+S2A1112*-A1112absS2pow*+S2A1112*A1112*+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_2077031470031862986(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_2077031470031862986(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_2077031470031862986(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif

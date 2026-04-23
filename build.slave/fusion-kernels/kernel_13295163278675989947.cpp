//Feature-sw_code:A1102A1102sin+sinA1102sin+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_13295163278675989947(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_13295163278675989947(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_13295163278675989947(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif

//Feature-sw_code:A1112A1112log+logA1112log+
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_8777880335271097754(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_8777880335271097754(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_8777880335271097754(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif

//Feature-sw_code:A1112A1112/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_5305202362360132607(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_5305202362360132607(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_5305202362360132607(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif

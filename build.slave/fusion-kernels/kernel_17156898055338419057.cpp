//Feature-sw_code:A1112ayfA1102axfdxb*A1112axfA1102ayfdyb*-A1102/A1102/
#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include "common.h"

extern "C" {
  void kernel_host_17156898055338419057(open_array *oa,int o);
}
#ifndef SUNWAY
extern "C" {
#endif
void kernel_sw_17156898055338419057(void** &list, int o) {
  open_array oa;
  oa.list = list;
  oa.o = o;
  kernel_host_17156898055338419057(&oa,oa.o);
  return ;
}
#ifndef SUNWAY
}
#endif

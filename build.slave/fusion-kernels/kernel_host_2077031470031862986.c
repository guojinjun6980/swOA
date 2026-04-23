#include "math.h"
#include "stdlib.h"
#include "stdio.h"
#include <crts.h>
#include "common.h"
extern SLAVE_FUN(kernel_slave_2077031470031862986)(void *);

void kernel_host_2077031470031862986(open_array *oa,int o) {
  CRTS_athread_spawn(kernel_slave_2077031470031862986, oa);
  CRTS_athread_join();
}

#ifndef __JIT_DRIVER_HPP__
#define __JIT_DRIVER_HPP__
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <linux/limits.h>
#include <errno.h>
#include <sys/wait.h>
#include <iostream>
#include <fstream>
#include <functional>
#include "Jit.hpp"
#include "utils/my_vector.h"
#include <dlfcn.h>
#include <unistd.h>
#include <sys/stat.h>
#include <unordered_map>
#include "mpi.h"
#include <sstream>
#include "utils/utils.hpp"

typedef std::shared_ptr<Jit> JitPtr;

using namespace std;

typedef void fusion_kernel_rawptr(void **&, int);
typedef void (*kernel_func)(void **&, int);
typedef std::function<fusion_kernel_rawptr> FusionKernelPtr;

typedef unordered_map<size_t, FusionKernelPtr> FKPtrMap;
typedef unordered_map<size_t, JitPtr> JitPoolMap;

class Jit_Driver
{
private:
  int havegcc = -1;
  FKPtrMap kernel_dict;
  JitPoolMap m_jit_pool;
  //******************* SQX EDITIED BEGIN *******************//
  int insert_gcc(size_t hash, const stringstream &code, const stringstream &sw_code, const stringstream &host_code, const stringstream &slave_code);

public:
  FusionKernelPtr get(size_t hash);

  void testgcc();
  void insert(size_t hash, const stringstream &code, const stringstream &sw_code, const stringstream &host_code, const stringstream &slave_code);
  static Jit_Driver *global()
  {
    static Jit_Driver jit;
    return &jit;
  }
};

#endif

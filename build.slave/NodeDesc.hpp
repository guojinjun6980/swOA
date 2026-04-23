/*
 * NodeDesc.hpp
 * information of each Node
 *
=======================================================*/

#ifndef __OP_DESC_HPP__
#define __OP_DESC_HPP__

#include "common.hpp"
#include <string>
#include <functional>
#include "utils/my_vector.h"

// define kernel raw pointer
typedef ArrayPtr kernel_rawptr (vector<ArrayPtr>&);

// define kernel function pointer
typedef std::function<kernel_rawptr> KernelPtr;

//typedef std::function<ArrayPtr(vector<ArrayPtr>&)> KernelPtr;

struct NodeDesc{
  NodeType type;    // operator type
  std::string name; // operator name
  std::string sy;   // operator symbol
  bool ew;          // is element-wise operation or not
  bool cl;          // change data layout or not
  std::string expr; // expression form
  KernelPtr func;   // operator function address
  int rt;           // result type
  bool T_func = false;              // ECNU addition: is transcendental function operator or not, for non-fusion version
  bool is_math_operater = false;    // ECNU addition: is math operator or not, for fusion version

  NodeDesc(){}
  
};

typedef vector<NodeDesc> OpDescList;

#endif


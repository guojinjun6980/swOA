/*
 * Operator.cpp
 * evaluate the expression graph
 *
=======================================================*/

#include "Operator.hpp"
#include "utils/utils.hpp"
#include "utils/calcTime.hpp"
#include "Kernel.hpp"
#ifdef _OSX_
#include "Jit_Driver.osx.hpp"
#else
#include "Jit_Driver.hpp"
#endif
#include "Grid.hpp"
#include <fstream>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "Diagnosis.hpp"
#include "fusion-kernels/Fusion_Kernel.hpp"
#include "Athread.hpp" //ECNU
#ifndef SUNWAY
#include <boost/format.hpp>
#endif
#include <regex>
#include <map>
#include <vector>
#include <string>
#include <algorithm>

#define SKIP_GEN_KERNELS_JIT_WITH_OP 1 //ECNU
#define USE_MATH_OPS_OPTIMIZATION 0 //ECNU

using namespace oa::kernel;

namespace oa
{
  namespace ops
  {

    // needs to set all attributes to the new node
    NodePtr new_node(const ArrayPtr &ap)
    {
      NodePtr np = NodePool::global()->get();
      np->set_type(TYPE_DATA);
      np->set_data(ap);
      np->set_data_type(ap->get_data_type());
      np->set_shape(ap->shape());
      np->set_scalar(ap->is_scalar());
      np->set_seqs(ap->is_seqs());
      np->set_pos(ap->get_pos());
      np->set_bitset(ap->get_bitset());
      np->set_pseudo(ap->is_pseudo());
      // np->set_data_list_size(1);

      return np;
    }

    // only operator min_max & rep will call this function
    // other binary operator will call new_node_type in modules
    NodePtr new_node(NodeType type, NodePtr u, NodePtr v)
    {
      NodePtr np = NodePool::global()->get();
      np->set_type(type);
      np->add_input(0, u);
      np->add_input(1, v);
      np->set_lbound({{0, 0, 0}});
      np->set_rbound({{0, 0, 0}});
      np->set_update();
      np->set_data_type(u->get_data_type());

      if (u->get_pos() != -1)
        np->set_pos(u->get_pos());
      else if (v->get_pos() != -1)
        np->set_pos(v->get_pos());

      if (type == TYPE_REP)
      {
        Shape sp = u->shape();
        int *rep_dim = (int *)v->get_data()->get_buffer();
        sp[0] *= rep_dim[0];
        sp[1] *= rep_dim[1];
        sp[2] *= rep_dim[2];
        np->set_shape(sp);
        np->set_bitset();
      }
      return np;
    }

    const NodeDesc &get_node_desc(NodeType type)
    {

      static bool has_init = false;
      static OpDescList s;

      // use NodeType.fypp to initialize the NodeDesc
      if (!has_init)
      {
        s.resize(NUM_NODE_TYPES);
        // intialize node descriptions.

        s[TYPE_UNKNOWN].type = TYPE_UNKNOWN;
        s[TYPE_UNKNOWN].name = "unknown";
        s[TYPE_UNKNOWN].sy = "slice";
        s[TYPE_UNKNOWN].ew = true;
        s[TYPE_UNKNOWN].cl = false;
        s[TYPE_UNKNOWN].expr = "";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_UNKNOWN].func = NULL;

        ///!:else
        /// s[TYPE_UNKNOWN].func = NULL;
        ///!:endif

        s[TYPE_UNKNOWN].rt = 0;

        s[TYPE_DATA].type = TYPE_DATA;
        s[TYPE_DATA].name = "data";
        s[TYPE_DATA].sy = "";
        s[TYPE_DATA].ew = true;
        s[TYPE_DATA].cl = false;
        s[TYPE_DATA].expr = "";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DATA].func = NULL;

        ///!:else
        /// s[TYPE_DATA].func = NULL;
        ///!:endif

        s[TYPE_DATA].rt = 0;

        s[TYPE_REF].type = TYPE_REF;
        s[TYPE_REF].name = "ref";
        s[TYPE_REF].sy = "";
        s[TYPE_REF].ew = false;
        s[TYPE_REF].cl = false;
        s[TYPE_REF].expr = "";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_REF].func = NULL;

        ///!:else
        /// s[TYPE_REF].func = NULL;
        ///!:endif

        s[TYPE_REF].rt = 0;

        s[TYPE_PLUS].type = TYPE_PLUS;
        s[TYPE_PLUS].name = "plus";
        s[TYPE_PLUS].sy = "+";
        s[TYPE_PLUS].ew = true;
        s[TYPE_PLUS].cl = false;
        s[TYPE_PLUS].expr = "A+B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_PLUS].func = kernel_plus;

        ///!:else
        /// s[TYPE_PLUS].func = NULL;
        ///!:endif

        s[TYPE_PLUS].rt = 0;

        s[TYPE_MINUS].type = TYPE_MINUS;
        s[TYPE_MINUS].name = "minus";
        s[TYPE_MINUS].sy = "-";
        s[TYPE_MINUS].ew = true;
        s[TYPE_MINUS].cl = false;
        s[TYPE_MINUS].expr = "A-B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_MINUS].func = kernel_minus;

        ///!:else
        /// s[TYPE_MINUS].func = NULL;
        ///!:endif

        s[TYPE_MINUS].rt = 0;

        s[TYPE_MULT].type = TYPE_MULT;
        s[TYPE_MULT].name = "mult";
        s[TYPE_MULT].sy = "*";
        s[TYPE_MULT].ew = true;
        s[TYPE_MULT].cl = false;
        s[TYPE_MULT].expr = "A*B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_MULT].func = kernel_mult;

        ///!:else
        /// s[TYPE_MULT].func = NULL;
        ///!:endif

        s[TYPE_MULT].rt = 0;

        s[TYPE_DIVD].type = TYPE_DIVD;
        s[TYPE_DIVD].name = "divd";
        s[TYPE_DIVD].sy = "/";
        s[TYPE_DIVD].ew = true;
        s[TYPE_DIVD].cl = false;
        s[TYPE_DIVD].expr = "A/B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DIVD].func = kernel_divd;

        ///!:else
        /// s[TYPE_DIVD].func = NULL;
        ///!:endif

        s[TYPE_DIVD].rt = 0;

        s[TYPE_GT].type = TYPE_GT;
        s[TYPE_GT].name = "gt";
        s[TYPE_GT].sy = ">";
        s[TYPE_GT].ew = false;
        s[TYPE_GT].cl = false;
        s[TYPE_GT].expr = "A>B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_GT].func = kernel_gt;

        ///!:else
        /// s[TYPE_GT].func = NULL;
        ///!:endif

        s[TYPE_GT].rt = 0;

        s[TYPE_GE].type = TYPE_GE;
        s[TYPE_GE].name = "ge";
        s[TYPE_GE].sy = ">=";
        s[TYPE_GE].ew = false;
        s[TYPE_GE].cl = false;
        s[TYPE_GE].expr = "A>=B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_GE].func = kernel_ge;

        ///!:else
        /// s[TYPE_GE].func = NULL;
        ///!:endif

        s[TYPE_GE].rt = 0;

        s[TYPE_LT].type = TYPE_LT;
        s[TYPE_LT].name = "lt";
        s[TYPE_LT].sy = "<";
        s[TYPE_LT].ew = false;
        s[TYPE_LT].cl = false;
        s[TYPE_LT].expr = "A<B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_LT].func = kernel_lt;

        ///!:else
        /// s[TYPE_LT].func = NULL;
        ///!:endif

        s[TYPE_LT].rt = 0;

        s[TYPE_LE].type = TYPE_LE;
        s[TYPE_LE].name = "le";
        s[TYPE_LE].sy = "<=";
        s[TYPE_LE].ew = false;
        s[TYPE_LE].cl = false;
        s[TYPE_LE].expr = "A<=B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_LE].func = kernel_le;

        ///!:else
        /// s[TYPE_LE].func = NULL;
        ///!:endif

        s[TYPE_LE].rt = 0;

        s[TYPE_EQ].type = TYPE_EQ;
        s[TYPE_EQ].name = "eq";
        s[TYPE_EQ].sy = "==";
        s[TYPE_EQ].ew = false;
        s[TYPE_EQ].cl = false;
        s[TYPE_EQ].expr = "A==B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_EQ].func = kernel_eq;

        ///!:else
        /// s[TYPE_EQ].func = NULL;
        ///!:endif

        s[TYPE_EQ].rt = 0;

        s[TYPE_NE].type = TYPE_NE;
        s[TYPE_NE].name = "ne";
        s[TYPE_NE].sy = "!=";
        s[TYPE_NE].ew = false;
        s[TYPE_NE].cl = false;
        s[TYPE_NE].expr = "A/=B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_NE].func = kernel_ne;

        ///!:else
        /// s[TYPE_NE].func = NULL;
        ///!:endif

        s[TYPE_NE].rt = 0;

        s[TYPE_MIN].type = TYPE_MIN;
        s[TYPE_MIN].name = "min";
        s[TYPE_MIN].sy = "min";
        s[TYPE_MIN].ew = false;
        s[TYPE_MIN].cl = false;
        s[TYPE_MIN].expr = "min";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_MIN].func = kernel_min;

        ///!:else
        /// s[TYPE_MIN].func = NULL;
        ///!:endif

        s[TYPE_MIN].rt = 0;

        s[TYPE_MAX].type = TYPE_MAX;
        s[TYPE_MAX].name = "max";
        s[TYPE_MAX].sy = "max";
        s[TYPE_MAX].ew = false;
        s[TYPE_MAX].cl = false;
        s[TYPE_MAX].expr = "max";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_MAX].func = kernel_max;

        ///!:else
        /// s[TYPE_MAX].func = NULL;
        ///!:endif

        s[TYPE_MAX].rt = 0;

        s[TYPE_MIN_AT].type = TYPE_MIN_AT;
        s[TYPE_MIN_AT].name = "min_at";
        s[TYPE_MIN_AT].sy = "min";
        s[TYPE_MIN_AT].ew = false;
        s[TYPE_MIN_AT].cl = false;
        s[TYPE_MIN_AT].expr = "min_at";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_MIN_AT].func = kernel_min_at;

        ///!:else
        /// s[TYPE_MIN_AT].func = NULL;
        ///!:endif

        s[TYPE_MIN_AT].rt = 0;

        s[TYPE_MAX_AT].type = TYPE_MAX_AT;
        s[TYPE_MAX_AT].name = "max_at";
        s[TYPE_MAX_AT].sy = "max";
        s[TYPE_MAX_AT].ew = false;
        s[TYPE_MAX_AT].cl = false;
        s[TYPE_MAX_AT].expr = "max_at";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_MAX_AT].func = kernel_max_at;

        ///!:else
        /// s[TYPE_MAX_AT].func = NULL;
        ///!:endif

        s[TYPE_MAX_AT].rt = 0;

        s[TYPE_ABS_MAX].type = TYPE_ABS_MAX;
        s[TYPE_ABS_MAX].name = "abs_max";
        s[TYPE_ABS_MAX].sy = "abs_max";
        s[TYPE_ABS_MAX].ew = false;
        s[TYPE_ABS_MAX].cl = false;
        s[TYPE_ABS_MAX].expr = "";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_ABS_MAX].func = kernel_abs_max;

        ///!:else
        /// s[TYPE_ABS_MAX].func = NULL;
        ///!:endif

        s[TYPE_ABS_MAX].rt = 0;

        s[TYPE_ABS_MIN].type = TYPE_ABS_MIN;
        s[TYPE_ABS_MIN].name = "abs_min";
        s[TYPE_ABS_MIN].sy = "abs_min";
        s[TYPE_ABS_MIN].ew = false;
        s[TYPE_ABS_MIN].cl = false;
        s[TYPE_ABS_MIN].expr = "";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_ABS_MIN].func = kernel_abs_min;

        ///!:else
        /// s[TYPE_ABS_MIN].func = NULL;
        ///!:endif

        s[TYPE_ABS_MIN].rt = 0;

        s[TYPE_ABS_MAX_AT].type = TYPE_ABS_MAX_AT;
        s[TYPE_ABS_MAX_AT].name = "abs_max_at";
        s[TYPE_ABS_MAX_AT].sy = "abs_max";
        s[TYPE_ABS_MAX_AT].ew = false;
        s[TYPE_ABS_MAX_AT].cl = false;
        s[TYPE_ABS_MAX_AT].expr = "";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_ABS_MAX_AT].func = kernel_abs_max_at;

        ///!:else
        /// s[TYPE_ABS_MAX_AT].func = NULL;
        ///!:endif

        s[TYPE_ABS_MAX_AT].rt = 0;

        s[TYPE_ABS_MIN_AT].type = TYPE_ABS_MIN_AT;
        s[TYPE_ABS_MIN_AT].name = "abs_min_at";
        s[TYPE_ABS_MIN_AT].sy = "abs_min";
        s[TYPE_ABS_MIN_AT].ew = false;
        s[TYPE_ABS_MIN_AT].cl = false;
        s[TYPE_ABS_MIN_AT].expr = "";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_ABS_MIN_AT].func = kernel_abs_min_at;

        ///!:else
        /// s[TYPE_ABS_MIN_AT].func = NULL;
        ///!:endif

        s[TYPE_ABS_MIN_AT].rt = 0;

        s[TYPE_MIN2].type = TYPE_MIN2;
        s[TYPE_MIN2].name = "min2";
        s[TYPE_MIN2].sy = "min2";
        s[TYPE_MIN2].ew = false;
        s[TYPE_MIN2].cl = false;
        s[TYPE_MIN2].expr = "min";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_MIN2].func = kernel_min2;

        ///!:else
        /// s[TYPE_MIN2].func = NULL;
        ///!:endif

        s[TYPE_MIN2].rt = 0;

        s[TYPE_MAX2].type = TYPE_MAX2;
        s[TYPE_MAX2].name = "max2";
        s[TYPE_MAX2].sy = "max2";
        s[TYPE_MAX2].ew = false;
        s[TYPE_MAX2].cl = false;
        s[TYPE_MAX2].expr = "max";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_MAX2].func = kernel_max2;

        ///!:else
        /// s[TYPE_MAX2].func = NULL;
        ///!:endif

        s[TYPE_MAX2].rt = 0;

        s[TYPE_MAT_MULT].type = TYPE_MAT_MULT;
        s[TYPE_MAT_MULT].name = "mat_mult";
        s[TYPE_MAT_MULT].sy = "mat_mult";
        s[TYPE_MAT_MULT].ew = false;
        s[TYPE_MAT_MULT].cl = false;
        s[TYPE_MAT_MULT].expr = "mat_mult";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_MAT_MULT].func = kernel_mat_mult;

        ///!:else
        /// s[TYPE_MAT_MULT].func = NULL;
        ///!:endif

        s[TYPE_MAT_MULT].rt = 0;

        s[TYPE_POW].type = TYPE_POW;
        s[TYPE_POW].name = "pow";
        s[TYPE_POW].sy = "pow";
        s[TYPE_POW].ew = true;
        s[TYPE_POW].cl = false;
        s[TYPE_POW].expr = "(A)**M";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_POW].func = kernel_pow;

        ///!:else
        /// s[TYPE_POW].func = NULL;
        ///!:endif

        s[TYPE_POW].rt = 2;

        s[TYPE_EXP].type = TYPE_EXP;
        s[TYPE_EXP].name = "exp";
        s[TYPE_EXP].sy = "exp";
        s[TYPE_EXP].ew = true;
        s[TYPE_EXP].cl = false;
        s[TYPE_EXP].expr = "exp(A)";
        s[TYPE_EXP].T_func = false; //ECNU
        s[TYPE_EXP].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_EXP].func = kernel_exp;

        ///!:else
        /// s[TYPE_EXP].func = NULL;
        ///!:endif

        s[TYPE_EXP].rt = 2;

        s[TYPE_SIN].type = TYPE_SIN;
        s[TYPE_SIN].name = "sin";
        s[TYPE_SIN].sy = "sin";
        s[TYPE_SIN].ew = true;
        s[TYPE_SIN].cl = false;
        s[TYPE_SIN].expr = "sin(A)";
        s[TYPE_SIN].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_SIN].func = kernel_sin;

        ///!:else
        /// s[TYPE_SIN].func = NULL;
        ///!:endif

        s[TYPE_SIN].rt = 2;

        s[TYPE_TAN].type = TYPE_TAN;
        s[TYPE_TAN].name = "tan";
        s[TYPE_TAN].sy = "tan";
        s[TYPE_TAN].ew = true;
        s[TYPE_TAN].cl = false;
        s[TYPE_TAN].expr = "tan(A)";
        s[TYPE_TAN].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_TAN].func = kernel_tan;

        ///!:else
        /// s[TYPE_TAN].func = NULL;
        ///!:endif

        s[TYPE_TAN].rt = 2;

        s[TYPE_COS].type = TYPE_COS;
        s[TYPE_COS].name = "cos";
        s[TYPE_COS].sy = "cos";
        s[TYPE_COS].ew = true;
        s[TYPE_COS].cl = false;
        s[TYPE_COS].expr = "cos(A)";
        s[TYPE_COS].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_COS].func = kernel_cos;

        ///!:else
        /// s[TYPE_COS].func = NULL;
        ///!:endif

        s[TYPE_COS].rt = 2;

        s[TYPE_RCP].type = TYPE_RCP;
        s[TYPE_RCP].name = "rcp";
        s[TYPE_RCP].sy = "rcp";
        s[TYPE_RCP].ew = true;
        s[TYPE_RCP].cl = false;
        s[TYPE_RCP].expr = "1.0/A";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_RCP].func = kernel_rcp;

        ///!:else
        /// s[TYPE_RCP].func = NULL;
        ///!:endif

        s[TYPE_RCP].rt = 2;

        s[TYPE_SQRT].type = TYPE_SQRT;
        s[TYPE_SQRT].name = "sqrt";
        s[TYPE_SQRT].sy = "sqrt";
        s[TYPE_SQRT].ew = true;
        s[TYPE_SQRT].cl = false;
        s[TYPE_SQRT].expr = "sqrt(A)";
        s[TYPE_SQRT].T_func = false; // ECNU
        s[TYPE_SQRT].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_SQRT].func = kernel_sqrt;

        ///!:else
        /// s[TYPE_SQRT].func = NULL;
        ///!:endif

        s[TYPE_SQRT].rt = 2;

        s[TYPE_ASIN].type = TYPE_ASIN;
        s[TYPE_ASIN].name = "asin";
        s[TYPE_ASIN].sy = "asin";
        s[TYPE_ASIN].ew = true;
        s[TYPE_ASIN].cl = false;
        s[TYPE_ASIN].expr = "asin(A)";
        s[TYPE_ASIN].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_ASIN].func = kernel_asin;

        ///!:else
        /// s[TYPE_ASIN].func = NULL;
        ///!:endif

        s[TYPE_ASIN].rt = 2;

        s[TYPE_ACOS].type = TYPE_ACOS;
        s[TYPE_ACOS].name = "acos";
        s[TYPE_ACOS].sy = "acos";
        s[TYPE_ACOS].ew = true;
        s[TYPE_ACOS].cl = false;
        s[TYPE_ACOS].expr = "acos(A)";
        s[TYPE_ACOS].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_ACOS].func = kernel_acos;

        ///!:else
        /// s[TYPE_ACOS].func = NULL;
        ///!:endif

        s[TYPE_ACOS].rt = 2;

        s[TYPE_ATAN].type = TYPE_ATAN;
        s[TYPE_ATAN].name = "atan";
        s[TYPE_ATAN].sy = "atan";
        s[TYPE_ATAN].ew = true;
        s[TYPE_ATAN].cl = false;
        s[TYPE_ATAN].expr = "atan(A)";
        s[TYPE_ATAN].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_ATAN].func = kernel_atan;

        ///!:else
        /// s[TYPE_ATAN].func = NULL;
        ///!:endif

        s[TYPE_ATAN].rt = 2;

        s[TYPE_ABS].type = TYPE_ABS;
        s[TYPE_ABS].name = "abs";
        s[TYPE_ABS].sy = "abs";
        s[TYPE_ABS].ew = true;
        s[TYPE_ABS].cl = false;
        s[TYPE_ABS].expr = "abs(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_ABS].func = kernel_abs;

        ///!:else
        /// s[TYPE_ABS].func = NULL;
        ///!:endif

        s[TYPE_ABS].rt = 2;

        s[TYPE_LOG].type = TYPE_LOG;
        s[TYPE_LOG].name = "log";
        s[TYPE_LOG].sy = "log";
        s[TYPE_LOG].ew = true;
        s[TYPE_LOG].cl = false;
        s[TYPE_LOG].expr = "log(A)";
        s[TYPE_LOG].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_LOG].func = kernel_log;

        ///!:else
        /// s[TYPE_LOG].func = NULL;
        ///!:endif

        s[TYPE_LOG].rt = 2;

        s[TYPE_UPLUS].type = TYPE_UPLUS;
        s[TYPE_UPLUS].name = "uplus";
        s[TYPE_UPLUS].sy = "+";
        s[TYPE_UPLUS].ew = true;
        s[TYPE_UPLUS].cl = false;
        s[TYPE_UPLUS].expr = "+(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_UPLUS].func = kernel_uplus;

        ///!:else
        /// s[TYPE_UPLUS].func = NULL;
        ///!:endif

        s[TYPE_UPLUS].rt = 2;

        s[TYPE_UMINUS].type = TYPE_UMINUS;
        s[TYPE_UMINUS].name = "uminus";
        s[TYPE_UMINUS].sy = "-";
        s[TYPE_UMINUS].ew = true;
        s[TYPE_UMINUS].cl = false;
        s[TYPE_UMINUS].expr = "-(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_UMINUS].func = kernel_uminus;

        ///!:else
        /// s[TYPE_UMINUS].func = NULL;
        ///!:endif

        s[TYPE_UMINUS].rt = 2;

        s[TYPE_LOG10].type = TYPE_LOG10;
        s[TYPE_LOG10].name = "log10";
        s[TYPE_LOG10].sy = "log10";
        s[TYPE_LOG10].ew = true;
        s[TYPE_LOG10].cl = false;
        s[TYPE_LOG10].expr = "log10(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_LOG10].func = kernel_log10;

        ///!:else
        /// s[TYPE_LOG10].func = NULL;
        ///!:endif

        s[TYPE_LOG10].rt = 2;

        s[TYPE_TANH].type = TYPE_TANH;
        s[TYPE_TANH].name = "tanh";
        s[TYPE_TANH].sy = "tanh";
        s[TYPE_TANH].ew = true;
        s[TYPE_TANH].cl = false;
        s[TYPE_TANH].expr = "tanh(A)";
        s[TYPE_TANH].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_TANH].func = kernel_tanh;

        ///!:else
        /// s[TYPE_TANH].func = NULL;
        ///!:endif

        s[TYPE_TANH].rt = 2;

        s[TYPE_SINH].type = TYPE_SINH;
        s[TYPE_SINH].name = "sinh";
        s[TYPE_SINH].sy = "sinh";
        s[TYPE_SINH].ew = true;
        s[TYPE_SINH].cl = false;
        s[TYPE_SINH].expr = "sinh(A)";
        s[TYPE_SINH].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_SINH].func = kernel_sinh;

        ///!:else
        /// s[TYPE_SINH].func = NULL;
        ///!:endif

        s[TYPE_SINH].rt = 2;

        s[TYPE_COSH].type = TYPE_COSH;
        s[TYPE_COSH].name = "cosh";
        s[TYPE_COSH].sy = "cosh";
        s[TYPE_COSH].ew = true;
        s[TYPE_COSH].cl = false;
        s[TYPE_COSH].expr = "cosh(A)";
        s[TYPE_COSH].is_math_operater = true && USE_MATH_OPS_OPTIMIZATION;  //ECNU

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_COSH].func = kernel_cosh;

        ///!:else
        /// s[TYPE_COSH].func = NULL;
        ///!:endif

        s[TYPE_COSH].rt = 2;

        s[TYPE_DXC].type = TYPE_DXC;
        s[TYPE_DXC].name = "dxc";
        s[TYPE_DXC].sy = "dxc";
        s[TYPE_DXC].ew = true;
        s[TYPE_DXC].cl = false;
        s[TYPE_DXC].expr = "DXC(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DXC].func = kernel_dxc;

        ///!:else
        /// s[TYPE_DXC].func = NULL;
        ///!:endif

        s[TYPE_DXC].rt = 2;

        s[TYPE_DYC].type = TYPE_DYC;
        s[TYPE_DYC].name = "dyc";
        s[TYPE_DYC].sy = "dyc";
        s[TYPE_DYC].ew = true;
        s[TYPE_DYC].cl = false;
        s[TYPE_DYC].expr = "DYC(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DYC].func = kernel_dyc;

        ///!:else
        /// s[TYPE_DYC].func = NULL;
        ///!:endif

        s[TYPE_DYC].rt = 2;

        s[TYPE_DZC].type = TYPE_DZC;
        s[TYPE_DZC].name = "dzc";
        s[TYPE_DZC].sy = "dzc";
        s[TYPE_DZC].ew = true;
        s[TYPE_DZC].cl = false;
        s[TYPE_DZC].expr = "DZC(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DZC].func = kernel_dzc;

        ///!:else
        /// s[TYPE_DZC].func = NULL;
        ///!:endif

        s[TYPE_DZC].rt = 2;

        s[TYPE_AXB].type = TYPE_AXB;
        s[TYPE_AXB].name = "axb";
        s[TYPE_AXB].sy = "axb";
        s[TYPE_AXB].ew = true;
        s[TYPE_AXB].cl = false;
        s[TYPE_AXB].expr = "AXB(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_AXB].func = kernel_axb;

        ///!:else
        /// s[TYPE_AXB].func = NULL;
        ///!:endif

        s[TYPE_AXB].rt = 2;

        s[TYPE_AXF].type = TYPE_AXF;
        s[TYPE_AXF].name = "axf";
        s[TYPE_AXF].sy = "axf";
        s[TYPE_AXF].ew = true;
        s[TYPE_AXF].cl = false;
        s[TYPE_AXF].expr = "AXF(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_AXF].func = kernel_axf;

        ///!:else
        /// s[TYPE_AXF].func = NULL;
        ///!:endif

        s[TYPE_AXF].rt = 2;

        s[TYPE_AYB].type = TYPE_AYB;
        s[TYPE_AYB].name = "ayb";
        s[TYPE_AYB].sy = "ayb";
        s[TYPE_AYB].ew = true;
        s[TYPE_AYB].cl = false;
        s[TYPE_AYB].expr = "AYB(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_AYB].func = kernel_ayb;

        ///!:else
        /// s[TYPE_AYB].func = NULL;
        ///!:endif

        s[TYPE_AYB].rt = 2;

        s[TYPE_AYF].type = TYPE_AYF;
        s[TYPE_AYF].name = "ayf";
        s[TYPE_AYF].sy = "ayf";
        s[TYPE_AYF].ew = true;
        s[TYPE_AYF].cl = false;
        s[TYPE_AYF].expr = "AYF(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_AYF].func = kernel_ayf;

        ///!:else
        /// s[TYPE_AYF].func = NULL;
        ///!:endif

        s[TYPE_AYF].rt = 2;

        s[TYPE_AZB].type = TYPE_AZB;
        s[TYPE_AZB].name = "azb";
        s[TYPE_AZB].sy = "azb";
        s[TYPE_AZB].ew = true;
        s[TYPE_AZB].cl = false;
        s[TYPE_AZB].expr = "AZB(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_AZB].func = kernel_azb;

        ///!:else
        /// s[TYPE_AZB].func = NULL;
        ///!:endif

        s[TYPE_AZB].rt = 2;

        s[TYPE_AZF].type = TYPE_AZF;
        s[TYPE_AZF].name = "azf";
        s[TYPE_AZF].sy = "azf";
        s[TYPE_AZF].ew = true;
        s[TYPE_AZF].cl = false;
        s[TYPE_AZF].expr = "AZF(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_AZF].func = kernel_azf;

        ///!:else
        /// s[TYPE_AZF].func = NULL;
        ///!:endif

        s[TYPE_AZF].rt = 2;

        s[TYPE_DXB].type = TYPE_DXB;
        s[TYPE_DXB].name = "dxb";
        s[TYPE_DXB].sy = "dxb";
        s[TYPE_DXB].ew = true;
        s[TYPE_DXB].cl = false;
        s[TYPE_DXB].expr = "DXB(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DXB].func = kernel_dxb;

        ///!:else
        /// s[TYPE_DXB].func = NULL;
        ///!:endif

        s[TYPE_DXB].rt = 2;

        s[TYPE_DXF].type = TYPE_DXF;
        s[TYPE_DXF].name = "dxf";
        s[TYPE_DXF].sy = "dxf";
        s[TYPE_DXF].ew = true;
        s[TYPE_DXF].cl = false;
        s[TYPE_DXF].expr = "DXF(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DXF].func = kernel_dxf;

        ///!:else
        /// s[TYPE_DXF].func = NULL;
        ///!:endif

        s[TYPE_DXF].rt = 2;

        s[TYPE_DYB].type = TYPE_DYB;
        s[TYPE_DYB].name = "dyb";
        s[TYPE_DYB].sy = "dyb";
        s[TYPE_DYB].ew = true;
        s[TYPE_DYB].cl = false;
        s[TYPE_DYB].expr = "DYB(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DYB].func = kernel_dyb;

        ///!:else
        /// s[TYPE_DYB].func = NULL;
        ///!:endif

        s[TYPE_DYB].rt = 2;

        s[TYPE_DYF].type = TYPE_DYF;
        s[TYPE_DYF].name = "dyf";
        s[TYPE_DYF].sy = "dyf";
        s[TYPE_DYF].ew = true;
        s[TYPE_DYF].cl = false;
        s[TYPE_DYF].expr = "DYF(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DYF].func = kernel_dyf;

        ///!:else
        /// s[TYPE_DYF].func = NULL;
        ///!:endif

        s[TYPE_DYF].rt = 2;

        s[TYPE_DZB].type = TYPE_DZB;
        s[TYPE_DZB].name = "dzb";
        s[TYPE_DZB].sy = "dzb";
        s[TYPE_DZB].ew = true;
        s[TYPE_DZB].cl = false;
        s[TYPE_DZB].expr = "DZB(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DZB].func = kernel_dzb;

        ///!:else
        /// s[TYPE_DZB].func = NULL;
        ///!:endif

        s[TYPE_DZB].rt = 2;

        s[TYPE_DZF].type = TYPE_DZF;
        s[TYPE_DZF].name = "dzf";
        s[TYPE_DZF].sy = "dzf";
        s[TYPE_DZF].ew = true;
        s[TYPE_DZF].cl = false;
        s[TYPE_DZF].expr = "DZF(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_DZF].func = kernel_dzf;

        ///!:else
        /// s[TYPE_DZF].func = NULL;
        ///!:endif

        s[TYPE_DZF].rt = 2;

        s[TYPE_SUM].type = TYPE_SUM;
        s[TYPE_SUM].name = "sum";
        s[TYPE_SUM].sy = "sum";
        s[TYPE_SUM].ew = false;
        s[TYPE_SUM].cl = false;
        s[TYPE_SUM].expr = "sum";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_SUM].func = kernel_sum;

        ///!:else
        /// s[TYPE_SUM].func = NULL;
        ///!:endif

        s[TYPE_SUM].rt = 0;

        s[TYPE_CSUM].type = TYPE_CSUM;
        s[TYPE_CSUM].name = "csum";
        s[TYPE_CSUM].sy = "csum";
        s[TYPE_CSUM].ew = false;
        s[TYPE_CSUM].cl = false;
        s[TYPE_CSUM].expr = "csum(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_CSUM].func = kernel_csum;

        ///!:else
        /// s[TYPE_CSUM].func = NULL;
        ///!:endif

        s[TYPE_CSUM].rt = 0;

        s[TYPE_OR].type = TYPE_OR;
        s[TYPE_OR].name = "or";
        s[TYPE_OR].sy = "||";
        s[TYPE_OR].ew = false;
        s[TYPE_OR].cl = false;
        s[TYPE_OR].expr = "A.or.B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_OR].func = kernel_or;

        ///!:else
        /// s[TYPE_OR].func = NULL;
        ///!:endif

        s[TYPE_OR].rt = 0;

        s[TYPE_AND].type = TYPE_AND;
        s[TYPE_AND].name = "and";
        s[TYPE_AND].sy = "&&";
        s[TYPE_AND].ew = false;
        s[TYPE_AND].cl = false;
        s[TYPE_AND].expr = "A.and.B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_AND].func = kernel_and;

        ///!:else
        /// s[TYPE_AND].func = NULL;
        ///!:endif

        s[TYPE_AND].rt = 0;

        s[TYPE_NOT].type = TYPE_NOT;
        s[TYPE_NOT].name = "not";
        s[TYPE_NOT].sy = "!";
        s[TYPE_NOT].ew = false;
        s[TYPE_NOT].cl = false;
        s[TYPE_NOT].expr = ".not.B";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_NOT].func = kernel_not;

        ///!:else
        /// s[TYPE_NOT].func = NULL;
        ///!:endif

        s[TYPE_NOT].rt = 0;

        s[TYPE_REP].type = TYPE_REP;
        s[TYPE_REP].name = "rep";
        s[TYPE_REP].sy = "rep";
        s[TYPE_REP].ew = false;
        s[TYPE_REP].cl = true;
        s[TYPE_REP].expr = "rep(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_REP].func = kernel_rep;

        ///!:else
        /// s[TYPE_REP].func = NULL;
        ///!:endif

        s[TYPE_REP].rt = 0;

        s[TYPE_SHIFT].type = TYPE_SHIFT;
        s[TYPE_SHIFT].name = "shift";
        s[TYPE_SHIFT].sy = "shift";
        s[TYPE_SHIFT].ew = false;
        s[TYPE_SHIFT].cl = false;
        s[TYPE_SHIFT].expr = "shift(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_SHIFT].func = kernel_shift;

        ///!:else
        /// s[TYPE_SHIFT].func = NULL;
        ///!:endif

        s[TYPE_SHIFT].rt = 0;

        s[TYPE_CIRCSHIFT].type = TYPE_CIRCSHIFT;
        s[TYPE_CIRCSHIFT].name = "circshift";
        s[TYPE_CIRCSHIFT].sy = "circshift";
        s[TYPE_CIRCSHIFT].ew = false;
        s[TYPE_CIRCSHIFT].cl = false;
        s[TYPE_CIRCSHIFT].expr = "circshift(A)";

        ///!:if (('A' <= i[3] and i[3] <= 'F') or name == 'pow' or name == 'not')
        s[TYPE_CIRCSHIFT].func = kernel_circshift;

        ///!:else
        /// s[TYPE_CIRCSHIFT].func = NULL;
        ///!:endif

        s[TYPE_CIRCSHIFT].rt = 0;

        has_init = true;
      }
      return s.at(type);
    }

    // write the expression graph into filename.dot
    void write_graph(const NodePtr &root, bool is_root, const char *filename)
    {
      if (MPI_RANK > 0)
        return;
      static std::ofstream ofs;
      if (is_root)
      {
        ofs.open(filename);
        ofs << "digraph G {" << endl;
      }
      int id = root->get_id();
      ofs << id;

      const NodeDesc &nd = get_node_desc(root->type());

      // char buffer[500];

      // sprintf(buffer, "[label=\"[%s]\\n id=%d \n (ref:%d) "
      //  "\n (lb:%d %d %d) \n (rb: %d %d %d) \n (pseudo: %d) \n (up: %d)\"];",
      // nd.name, id, root.use_count(),
      // root->get_lbound()[0], root->get_lbound()[1], root->get_lbound()[2],
      // root->get_rbound()[0], root->get_rbound()[1], root->get_rbound()[2],
      // root->is_pseudo(), root->need_update());

      // ofs<<buffer<<endl;
#ifndef SUNWAY
      ofs << boost::format("[label=\"[%s]\\n id=%d \n (ref:%d) "
                           "\n (lb:%d %d %d) \n (rb: %d %d %d) \n (up: %d)\"];") %
                 nd.name % id % root.use_count() % root->get_lbound()[0] % root->get_lbound()[1] % root->get_lbound()[2] % root->get_rbound()[0] % root->get_rbound()[1] % root->get_rbound()[2] % root->need_update()
          << endl;
#endif
      for (int i = 0; i < root->input_size(); i++)
      {
        write_graph(root->input(i), false, filename);
        ofs << id << "->" << root->input(i)->get_id() << ";" << endl;
      }

      if (is_root)
      {
        ofs << "}" << endl;
        ofs.close();
      }
    }

    // force eval the expression graph, only use basic kernels
    ArrayPtr force_eval(NodePtr A)
    {
      if (A->has_data())
        return A->get_data();

      vector<ArrayPtr> ops_ap;
      for (int i = 0; i < A->input_size(); i++)
      {
        ops_ap.push_back(force_eval(A->input(i)));
      }

      const NodeDesc &nd = get_node_desc(A->type());
      KernelPtr kernel_addr = nd.func;
      ArrayPtr ap = kernel_addr(ops_ap);
      ap->set_pseudo(A->is_pseudo());
      ap->set_bitset(A->get_bitset());
      ap->set_pos(A->get_pos());

      return ap;
    }

    // based on specific NodeType to change the lbound
    oa_int3 change_lbound(NodeType type, oa_int3 lb)
    {
      switch (type)
      {
      case TYPE_AXB:
      case TYPE_DXB:
      case TYPE_DXC:
        lb[0] = 1;
        break;
      case TYPE_AYB:
      case TYPE_DYB:
      case TYPE_DYC:
        lb[1] = 1;
        break;
      case TYPE_AZB:
      case TYPE_DZB:
      case TYPE_DZC:
        lb[2] = 1;
        break;
      default:
        break;
      }
      return lb;
    }

    // based on specific NodeType to change the rbound
    oa_int3 change_rbound(NodeType type, oa_int3 rb)
    {
      switch (type)
      {
      case TYPE_AXF:
      case TYPE_DXF:
      case TYPE_DXC:
        rb[0] = 1;
        break;
      case TYPE_AYF:
      case TYPE_DYF:
      case TYPE_DYC:
        rb[1] = 1;
        break;
      case TYPE_AZF:
      case TYPE_DZF:
      case TYPE_DZC:
        rb[2] = 1;
        break;
      default:
        break;
      }
      return rb;
    }

    //
    // =======================================================
    // to evaluate expression like A = B + C + D
    // we need to pass parameters to the fusion kernel
    // like: the data pointer to ans A, parameters B, C & D
    //       the shape of ans A, parameters B, C & D etc.
    // =======================================================
    //
    // NodePtr A :  the root of (sub)expression graph
    // list:        the data list which used in fusion kernel
    // update_list: the array list which needs to update boundary
    // S:           the shape of array in data list which used in fusion kernel
    // ptr:         the final Partition pointer of ans
    // bt:          the final bitset of ans
    // lb_list:     the lbound list of array in data list which used in fusion kernel
    // rb_list:     the rbound list of array in data list which used in fusion kernel
    // lb_now:      the lbound from the root to the current node
    // rb_now:      the rbound from the root to the current node
    // data_list:   the data list of different shape, to check whether data has to transfer or not
    //
    void get_kernel_parameter_with_op(NodePtr A, vector<void *> &list,
                                      vector<ArrayPtr> &update_list, vector<oa_int3> &S, PartitionPtr &ptr,
                                      bitset<3> &bt, vector<oa_int3> &lb_list, vector<oa_int3> &rb_list,
                                      oa_int3 lb_now, oa_int3 rb_now, vector<ArrayPtr> &data_list)
    {

      bool find_in_data_list;
      // oa::utils::tic("gkp_01");
      ArrayPtr ap;
      // oa::utils::toc("gkp_01");
      //  1. the Node is a data node, put data into list
      if (A->has_data())
      {
        // oa::utils::tic("gkp_02");
        ap = A->get_data();

        // oa::utils::toc("gkp_02");
        //  1.1 to check whether the ap needs to transfer or not
        // oa::utils::tic("gkp_03");
        if (!ap->is_scalar())
        {
          find_in_data_list = false;
          for (int i = 0; i < data_list.size(); i++)
          {
            if (ap->shape() == data_list[i]->shape())
            {
              PartitionPtr pp = ap->get_partition();
              if (!(pp->equal(data_list[i]->get_partition())))
              {
                // ap has the same shape with data_list[i], but the partition is not the same
                ap = oa::funcs::transfer(ap, data_list[i]->get_partition());
              }
              find_in_data_list = true;
              break;
            }
          }
          // it's the first time the shape appears
          if (!find_in_data_list)
            data_list.push_back(ap);
        }
        // oa::utils::toc("gkp_03");

        // 1.2 ap is a pseudo 3d, need to make_pseudo_3d
        // oa::utils::tic("gkp_04");
        if (ap->get_bitset() != bt && !ap->is_seqs_scalar() && ap->is_pseudo())
        {
          if (ap->has_pseudo_3d() == false)
          {
            ap->set_pseudo_3d(oa::funcs::make_psudo3d(ap));
          }
          ap = ap->get_pseudo_3d();
        }
        // oa::utils::toc("gkp_04");

        // oa::utils::tic("gkp_05");
        //  1.3 put the array's data into list
        list.push_back(ap->get_buffer());
        // oa::utils::toc("gkp_05");

        // oa::utils::tic("gkp_06");
        //  1.4 determine the answer's partition
        if (ptr == NULL && ap->get_bitset() == bt)
        {
          ptr = ap->get_partition();
        }
        // oa::utils::toc("gkp_06");

        // 1.5 put the buffer shape into S which needs in fusion kernel
        // put the lb_now & rb_now into lb_list & rb_list which needs in update boundary
        if (!A->is_seqs_scalar())
        {
          // oa::utils::tic("gkp_07");
          S.push_back(ap->buffer_shape());
          bool inupl = false;
          for (int i = 0; i < update_list.size(); i++)
          {
            if (ap->get_buffer() == update_list[i]->get_buffer())
            {
              if (lb_list[i] == lb_now && rb_list[i] == rb_now)
              {
                inupl = true;
                break;
              }
            }
          }
          // cout<<inupl<<endl;
          if (!inupl)
          {
            update_list.push_back(ap);
            lb_list.push_back(lb_now);
            rb_list.push_back(rb_now);
          }
          // oa::utils::toc("gkp_07");
        }
        return;
      }

      // oa::utils::tic("gkp_08");
      //  2. Operator node is not element wise, or need update
      const NodeDesc &nd = get_node_desc(A->type());
      // oa::utils::toc("gkp_08");
      //  if (!nd.ew || A->need_update()) {
      if (!nd.ew || A->need_update() || nd.T_func)
      { // ECNU modification
        // if (nd.T_func) cout << "get_kernel_parameter_with_op report: " << nd.sy << " is a transcendental function.\n";    //ECNU addition
        // need change need_update's state in order to evaluate recursively
        // oa::utils::tic("gkp_09");
        bool flag = A->need_update();
        A->set_update(false);
        // oa::utils::toc("gkp_09");
        ArrayPtr ap = eval(A);
        // oa::utils::tic("gkp_10");
        A->set_update(flag);
        // oa::utils::toc("gkp_10");

        // oa::utils::tic("gkp_11");
        //  2.1 to check whether the ap needs to transfer or not
        if (!ap->is_scalar())
        {
          find_in_data_list = false;
          for (int i = 0; i < data_list.size(); i++)
          {
            if (ap->shape() == data_list[i]->shape())
            {
              PartitionPtr pp = ap->get_partition();
              if (!(pp->equal(data_list[i]->get_partition())))
              {
                ap = oa::funcs::transfer(ap, data_list[i]->get_partition());
              }
              find_in_data_list = true;
              break;
            }
          }
          if (!find_in_data_list)
            data_list.push_back(ap);
        }
        // oa::utils::toc("gkp_11");

        // oa::utils::tic("gkp_12");
        //  2.2 ap is a pseudo 3d, need to make_pseudo_3d
        if (ap->get_bitset() != bt && !ap->is_seqs_scalar() && ap->is_pseudo())
        {
          if (ap->has_pseudo_3d() == false)
          {
            ap->set_pseudo_3d(oa::funcs::make_psudo3d(ap));
          }
          ap = ap->get_pseudo_3d();
        }
        // oa::utils::toc("gkp_12");

        // 2.3 put the array's data into list
        // oa::utils::tic("gkp_13");
        list.push_back(ap->get_buffer());
        // oa::utils::toc("gkp_13");

        // oa::utils::tic("gkp_14");
        //  2.4 determine the answer's partition
        if (ptr == NULL && ap->get_bitset() == bt)
        {
          ptr = ap->get_partition();
        }
        // oa::utils::toc("gkp_14");

        // 2.5 put the buffer shape into S which needs in fusion kernel
        // put the lb_now & rb_now into lb_list & rb_list which needs in update boundary
        if (!A->is_seqs_scalar())
        {
          // oa::utils::tic("gkp_15");
          S.push_back(ap->buffer_shape());
          bool inupl = false;
          for (int i = 0; i < update_list.size(); i++)
          {
            if (ap->get_buffer() == update_list[i]->get_buffer())
            {
              if (lb_list[i] == lb_now && rb_list[i] == rb_now)
              {
                inupl = true;
                break;
              }
            }
          }
          // cout<<inupl<<endl;
          if (!inupl)
          {
            update_list.push_back(ap);
            lb_list.push_back(lb_now);
            rb_list.push_back(rb_now);
          }
          // oa::utils::toc("gkp_15");
        }
        return;
      }

      // 3. it's an operator node, get kernel parameters from it's child node
      for (int i = 0; i < A->input_size(); i++)
      {
        get_kernel_parameter_with_op(A->input(i), list, update_list, S, ptr, bt,
                                     lb_list, rb_list, change_lbound(nd.type, lb_now), change_rbound(nd.type, rb_now), data_list);
      }

      // 4. if A is OPERATOR, need to bind grid if A.pos != -1
      if (A->input_size() == 1 && A->get_pos() != -1)
      {
        if (nd.type == TYPE_DXC ||
            nd.type == TYPE_DYC ||
            nd.type == TYPE_DZC ||
            nd.type == TYPE_DXB ||
            nd.type == TYPE_DXF ||
            nd.type == TYPE_DYB ||
            nd.type == TYPE_DYF ||
            nd.type == TYPE_DZB ||
            nd.type == TYPE_DZF)
        {

          // oa::utils::tic("gkp_16");
          //  4.1 get grid ptr
          ArrayPtr grid_ptr = Grid::global()->get_grid(A->get_pos(), nd.type);
          // oa::utils::toc("gkp_16");
          // oa::utils::tic("gkp_17");
          //  4.2 get the grid's data into list
          list.push_back(grid_ptr->get_buffer());
          // oa::utils::toc("gkp_17");
          // oa::utils::tic("gkp_18");
          //  4.3 put the buffer shape into S
          S.push_back(grid_ptr->buffer_shape());
          // oa::utils::toc("gkp_18");
          // if (g_debug) grid_ptr->display("test grid");
        }
      }
    }

    // =======================================================
    // evaluate the expression graph, which the root node is A
    // treat operator as element wise
    //
    //    case 1: if A has fusion kernel, use it to evaluate and return
    //    case 2: if A is a data node, just return it's data
    //    case 3: if A is not an element wise operator node
    //            or need to update, evaluate it's child first,
    //            after that, evaluate the A
    // =======================================================
    ArrayPtr eval(NodePtr A)
    {
      // 1. Node has hash value, means may have a fusion kernel
      if (A->hash())
      {
        // use A->hash() to get inside fusion kernel
        if (g_flag == 4)
          cout << "eval" << endl;
        if (g_flag == 4)
          cout << A->hash() << endl;
        // oa::utils::tic("eval_01");
        //  cout << "The kernel's hash value is " << A->hash() << endl;  //ECNU addition
        FusionKernelPtr fkptr = NULL;
        fkptr = Find_Static_Fusion_Kernel(A->hash());
        if (fkptr == NULL)
        {
          cout << "Slave version kernel was not found." << endl;  //ECNU addition
          // fkptr = Jit_Driver::global()->get(A->hash());
          // fkptr = Find_Static_Fusion_Kernel(A->hash()+1);
          fkptr = Jit_Driver::global()->get(A->hash());
          // cout<<A->hash()<<endl;
        }
        else
        {
          // cout << "Slave version is working." << endl;   //ECNU addition
        }
        // oa::utils::toc("eval_01");
        // FusionKernelPtr fkptr = Find_Static_Fusion_Kernel(A->feature_code());
        if (fkptr != NULL)
        {
          // prepare parameters used in fusion kernel
          // oa::utils::tic("eval_02");
          vector<void *> list;
          vector<oa_int3> S;
          vector<ArrayPtr> update_list;
          PartitionPtr par_ptr;
          bitset<3> bt = A->get_bitset();
          vector<oa_int3> lb_list;
          vector<oa_int3> rb_list;
          oa_int3 lb_now = {{0, 0, 0}};
          oa_int3 rb_now = {{0, 0, 0}};
          vector<ArrayPtr> data_list;
          // oa::utils::toc("eval_02");
          get_kernel_parameter_with_op(A,
                                       list, update_list, S, par_ptr, bt,
                                       lb_list, rb_list, lb_now, rb_now, data_list);

          // oa::utils::tic("eval_03");
          oa_int3 lb = A->get_lbound();
          oa_int3 rb = A->get_rbound();

          int sb = lb[0] + lb[1] + lb[2] + rb[0] + rb[1] + rb[2];
          int sz = update_list.size();
          vector<MPI_Request> reqs_list;
          // pthread_t tid;
          // step 1:  start of update boundary
          int ranksize = oa::MPI::global()->size();
          // oa::utils::toc("eval_03");
          // MPI_Barrier(MPI_COMM_WORLD);
          // oa::utils::tic("eval_04");
          if (sb && ranksize > 1)
          {
            for (int i = 0; i < sz; i++)
            {
              oa::utils::tic("update_ghost_start");
              oa::funcs::update_ghost_start(update_list[i], reqs_list, 4, lb_list[i], rb_list[i]);
              oa::utils::toc("update_ghost_start");
              oa::utils::tic("update_ghost_end");
              oa::funcs::update_ghost_end(reqs_list);
              oa::utils::toc("update_ghost_end");
            }
          }

          // oa::utils::toc("eval_04");
          //  put the answer array's data and shape into list
          // oa::utils::tic("eval_05");
          ArrayPtr ap = ArrayPool::global()->get(par_ptr, A->get_data_type());
          // oa::utils::toc("eval_05");
          // oa::utils::tic("eval_06");
          S.push_back(ap->buffer_shape());
          S.push_back(A->get_lbound());
          S.push_back(A->get_rbound());
          S.push_back(ap->local_shape());

          list.push_back(ap->get_buffer());
          list.push_back((void *)S.data());
          // oa::utils::toc("eval_06");
          // oa::utils::tic("eval_07");
          void **list_pointer = list.data();
          // oa::utils::toc("eval_07");

          // step 2:  calc_inside
          oa::utils::tic("fkptr");
          // cout<<A->hash()<<endl;
          fkptr(list_pointer, ap->get_stencil_width());
          oa::utils::toc("fkptr");

          if (sb)
          {
            // step 3:  end of update boundary
            // oa::funcs::update_ghost_end(reqs_list);
            // oa::MPI::wait_end(&tid);

            // step 4:  calc_outside
            // use A->hash() + 1 to get outside fusion kernel
            // FusionKernelPtr out_fkptr = Jit_Driver::global()->get(A->hash() + 1);
            // if (out_fkptr) out_fkptr(list_pointer, ap->get_stencil_width());

            // set the boundary to zeros based on lb & rb becased it used illegal data
            // oa::utils::tic("eval_08");
            oa::funcs::set_boundary_zeros(ap, lb, rb);
            // oa::utils::toc("eval_08");
          }

          // cout<<"fusion-kernel called"<<endl;

          // oa::utils::tic("eval_09");
          ap->set_bitset(A->get_bitset());
          ap->set_pos(A->get_pos());
          // oa::utils::toc("eval_09");
          return ap;
        }
      }

      // 2. Node is a data node, just return the data
      if (A->has_data())
        return A->get_data();

      // 3.1 Node is an operator node, and doesn't have fusion kernel
      // first, evaluate it's child node recursively
      vector<ArrayPtr> ops_ap;
      for (int i = 0; i < A->input_size(); i++)
      {
        ops_ap.push_back(eval(A->input(i)));
      }

      // 3.2 second, evaluate the node
      // oa::utils::tic("eval_10");
      ArrayPtr ap;
      // oa::utils::toc("eval_10");
      if (A->type() == TYPE_REF)
      {
        // oa::utils::tic("eval_11");
        ap = oa::funcs::subarray(ops_ap[0], A->get_ref());
        // oa::utils::toc("eval_11");
      }
      else
      {
        // oa::utils::tic("eval_12");
        const NodeDesc &nd = get_node_desc(A->type());
        KernelPtr kernel_addr = nd.func;
        // std::cout << "Using internel function to calculate." <<std::endl;
        ap = kernel_addr(ops_ap);
        ap->set_bitset(A->get_bitset());
        ap->set_pos(A->get_pos());
        // oa::utils::toc("eval_12");
      }
      return ap;
    }

    // =======================================================
    // Before evaluate the expression graph, we need to analyze the graph
    // Here's how we generate the fusion kernel for each sub expression graph
    //
    // exp: A = AXF(A) + sub(A+B+C)
    // there is two fusion kernels becasue of the sub operator
    //      kernel 1: ans = AXF(A) + tmp
    //      kernel 2: ans = A+B+C
    // =======================================================
    // NodePtr A :  the root of (sub)expression graph
    // is_root:     we only have to generate fusion kernels of the root node
    void gen_kernels_JIT_with_op(NodePtr root, NodePtr A, bool is_root)
    {
      // 1. if A is a data node, doesn't have to generate fusion kernel
      if (A->has_data()) return;

      const NodeDesc &nd = get_node_desc(A->type());

      // 2. if A is not element wise (like sum, rep, etc)
      //    need to generate it's children's fusion kernels recursively
      if (!nd.ew) {
      // if (!nd.ew || nd.T_func) { // ECNU modification
        // if (nd.T_func) cout << "gen_kernels_JIT_with_op report: " << nd.sy << " is a transcendental function.\n";    //ECNU addition
        for (int i = 0; i < A->input_size(); i++)
        {
          gen_kernels_JIT_with_op(root, A->input(i), true);
        }
        return;
      }

      // 3. if A's need update state is true, should generate fusion kernel
      if (A->need_update())
      {
        // should set update to false in order to generate kernels
        A->set_update(false);
        gen_kernels_JIT_with_op(root, A, true);
        A->set_update(true);
        return;
      }

      // 4. is root && A->depth >= 2, generate fusion kernel
      if (is_root && A->get_depth() >= 1)
      {
        stringstream ss1;
        stringstream code;
        stringstream sw_code;
        stringstream host_code;
        stringstream slave_code;
        stringstream __sw_point;
        stringstream __code;
        stringstream __point;
        stringstream __code_const;

        stringstream __point_in;
        stringstream __point_out;
        // stringstream __code_const_in;
        // stringstream __code_const_out;

        // generate hash code for tree
        tree_to_string_stack(A, ss1);
        std::hash<string> str_hash;
        size_t hash = str_hash(ss1.str());
        if (g_debug)
          cout << ss1.str() << endl;
        if (g_debug)
          cout << hash << endl;

        // if already have kernel function ptr, do nothing
        if (Jit_Driver::global()->get(hash) != NULL)
        {
          if (g_debug)
            cout << hash << endl;
          A->set_hash(hash);
          // return ;   shouldn't return!!!!
        }
        else
        {
          //******************* ECNU EDITED BEGIN *******************//
          //第一遍运行生成从核代码
          //第二遍运行时无需再次生成从核代码
          bool already_have_slave_fusion_kernel = false;
          FusionKernelPtr fkptr = NULL;
          fkptr = Find_Static_Fusion_Kernel(hash);
          if (fkptr != NULL && SKIP_GEN_KERNELS_JIT_WITH_OP) {
            A->set_hash(hash);
            // std::cout << "Skip gen_kernels_JIT_with_op." << std::endl;
            already_have_slave_fusion_kernel = true;
          }
          if (!already_have_slave_fusion_kernel) {
          //******************* ECNU EDITED END *******************//

          // else generate kernel function by JIT_Driver
          int id = 0;
          int S_id = 0;
          vector<int> int_id, float_id, double_id;
          tree_to_code_with_op(A, __code, __point, __point_in, __point_out, __sw_point, id, S_id, int_id, float_id, double_id);

          // JIT source code add function signature
          code_add_function_signature_with_op(code, sw_code, host_code, slave_code, hash, ss1);
          // JIT source code add const parameters
          code_add_const(__code_const, slave_code, int_id, float_id, double_id);
          // JIT source code add calc_inside
          code_add_calc_inside(code, __code_const, sw_code, slave_code, hash, __code, __point, __point_in, __point_out, int_id, float_id, double_id, __sw_point, A->get_data_type(), id, S_id, ss1, root);
          // for debug
          if (g_debug)
            cout << code.str() << endl;

          Jit_Driver::global()->insert(hash, code, sw_code, host_code, slave_code);
          // Add fusion kernel into JIT map
          // if (Find_Static_Fusion_Kernel(hash) == NULL && Find_Static_Fusion_Kernel(hash + 1) == NULL)
          if (fkptr == NULL && Find_Static_Fusion_Kernel(hash + 1) == NULL) //ECNU
          {
            // cout<<"error,need to insert:"<<hash<<endl;
            //  Jit_Driver::global()->insert(hash, code, sw_code, host_code, slave_code);
          }

          A->set_hash(hash);

          oa_int3 lb = A->get_lbound();
          oa_int3 rb = A->get_rbound();
          int sb = lb[0] + lb[1] + lb[2] + rb[0] + rb[1] + rb[2];

          // Add calc_outside
          if (sb)
          {
            // stringstream code_out;
            // size_t hash_out = hash + 1;
            // code_add_function_signature_with_op(code_out, hash_out);
            // code_add_const(code_out, int_id, float_id, double_id);
            // code_add_calc_outside(code_out, __code, A->get_data_type(), id, S_id);
            //// cout<<code_out.str()<<endl;
            // Jit_Driver::global()->insert(hash_out, code_out);
          }
          } //!already_have_slave_fusion_kernel:ECNU
        }
      }

      // 5. generate fusion kernels recursively
      for (int i = 0; i < A->input_size(); i++)
      {
        gen_kernels_JIT_with_op(root, A->input(i), false);
      }
    }

    // example: (A1+S2)*A3
    void tree_to_string(NodePtr A, stringstream &ss)
    {
      const NodeDesc &nd = get_node_desc(A->type());

      // only data or non-element-wise
      if (A->has_data() || !nd.ew || A->need_update())
      {
        if (A->is_seqs_scalar())
          ss << "S";
        else
          ss << "A";
        ss << A->get_data_type();
        return;
      }

      stringstream child[2];
      for (int i = 0; i < A->input_size(); i++)
      {
        tree_to_string(A->input(i), child[i]);
        // child[i] = tree_to_string(A->input(i));
      }

      switch (A->input_size())
      {
      case 1:
        if (nd.sy == "abs")
          switch (A->get_data_type())
          {
          case DATA_INT:
            ss << "abs"
               << "(" << child[0].str() << ")";
            break;
          case DATA_FLOAT:
            ss << "fabsf"
               << "(" << child[0].str() << ")";
            break;
          case DATA_DOUBLE:
            ss << "fabs"
               << "(" << child[0].str() << ")";
            break;
          default:
            ss << "fabs"
               << "(" << child[0].str() << ")";
            break;
          }
        else if (nd.sy == "sqrt")
          switch (A->get_data_type())
          {
          case DATA_FLOAT:
            ss << "sqrtf"
               << "(" << child[0].str() << ")";
            break;
          default:
            ss << "sqrt"
               << "(" << child[0].str() << ")";
            break;
          }
        else
          ss << nd.sy << "(" << child[0].str() << ")";
        break;
      case 2:
        if (nd.type == TYPE_POW)
        {
          ss << "pow(" << child[0].str() << "," << child[1].str() << ")";
        }
        else
        {
          ss << "(" << child[0].str() << ")" << nd.sy << "(" << child[1].str() << ")";
        }
        break;
      }

      return;
    }

    void tree_to_code_with_op(NodePtr A, stringstream &ss, stringstream &__point, stringstream &__point_in, stringstream &__point_out, stringstream &__sw_point, int &id, int &S_id,
                              vector<int> &int_id, vector<int> &float_id, vector<int> &double_id)
    {
      const NodeDesc &nd = get_node_desc(A->type());
      // cout << "tree_to_code_with_op report: " << nd.sy << endl;  //ECNU addition
      // data node
      if (A->has_data() || !nd.ew || A->need_update() || nd.T_func)
      {
        // if (nd.T_func) cout << "tree_to_code_with_op report: " << nd.sy << " is a transcendental function.\n";    //ECNU addition
        // scalar
        if (A->is_seqs_scalar())
        {
          switch (A->get_data_type())
          {
          case DATA_INT:
            ss << "I_";
            ss << int_id.size();
            int_id.push_back(id);
            break;
          case DATA_FLOAT:
            ss << "F_";
            ss << float_id.size();
            float_id.push_back(id);
            break;
          case DATA_DOUBLE:
            ss << "D_";
            ss << double_id.size();
            double_id.push_back(id);
            break;
          }
          // [i][j][k] based on node bitset
        }
        else
        {
          switch (A->get_data_type())
          {
          case DATA_INT:
            __sw_point << "  int *list_" << id << ";  list_" << id << " = (int *) slave_oa.list[" << id << "];\n";
            __point << "  int *list_" << id << ";  list_" << id << " = (int *) list[" << id << "];\n";
            break;
          case DATA_FLOAT:
            __sw_point << "  float *list_" << id << ";  list_" << id << " = (float *) slave_oa.list[" << id << "];\n";
            __point << "  float *list_" << id << ";  list_" << id << " = (float *) list[" << id << "];\n";
            break;
          case DATA_DOUBLE:
            __sw_point << "  double *list_" << id << ";  list_" << id << " = (double *) slave_oa.list[" << id << "];\n";
            __point << "  double *list_" << id << ";  list_" << id << " = (double *) list[" << id << "];\n";
            break;
          }
          /*
            ss<<"(";
            switch(A->get_data_type()) {
              case DATA_INT:
                ss<<"(int*)";
                break;
              case DATA_FLOAT:
                ss<<"(float*)";
                break;
              case DATA_DOUBLE:
                ss<<"(double*)";
                break;
            }
            */
          ss << "list_" << id;

          char pos_i[3] = "oi";
          char pos_j[3] = "oj";
          char pos_k[3] = "ok";

          bitset<3> bit = A->get_bitset();
          ss << "[calc_id2(" << pos_i[bit[2]] << ",";
          ss << pos_j[bit[1]] << ",";
          ss << pos_k[bit[0]] << ",S" << S_id << "_0,S" << S_id << "_1)]";
          S_id++;
        }
        id++;
        return;
      }

      stringstream child[2];
      for (int i = 0; i < A->input_size(); i++)
      {
        tree_to_code_with_op(A->input(i), child[i], __point, __point_in, __point_out, __sw_point, id, S_id,
                             int_id, float_id, double_id);
        // child[i] = tree_to_string(A->input(i));
      }

      switch (A->input_size())
      {
      case 1:
        if (nd.type == TYPE_UNKNOWN)
        {
          string in = child[0].str();
          // printf("in Operator, k = %d\n", A->get_slice());
          string out = replace_string(in, "k", to_string(A->get_slice()));
          ss << out;
        }
        else
          change_string_with_op(ss, child[0].str(), nd);
        // bind grid if A.pos != -1
        // std::cout << "A->get_pos() = " << A->get_pos() << std::endl;  //ECNU
        if (A->get_pos() != -1)
        {
          if (nd.type == TYPE_DXC ||
              nd.type == TYPE_DYC ||
              nd.type == TYPE_DZC ||
              nd.type == TYPE_DXB ||
              nd.type == TYPE_DXF ||
              nd.type == TYPE_DYB ||
              nd.type == TYPE_DYF ||
              nd.type == TYPE_DZB ||
              nd.type == TYPE_DZF)
          {

            // get grid ptr
            ArrayPtr grid_ptr = Grid::global()->get_grid(A->get_pos(), nd.type);

            ss << "/";
            switch (A->get_data_type())
            {
            case DATA_INT:
              __sw_point << "  int *list_" << id << ";  list_" << id << " = (int *) slave_oa.list[" << id << "];\n";
              __point << "  int *list_" << id << ";  list_" << id << " = (int *) list[" << id << "];\n";
              break;
            case DATA_FLOAT:
              __sw_point << "  float *list_" << id << ";  list_" << id << " = (float *) slave_oa.list[" << id << "];\n";
              __point << "  float *list_" << id << ";  list_" << id << " = (float *) list[" << id << "];\n";
              break;
            case DATA_DOUBLE:
              __sw_point << "  double *list_" << id << ";  list_" << id << " = (double *) slave_oa.list[" << id << "];\n";
              __point << "  double *list_" << id << ";  list_" << id << " = (double *) list[" << id << "];\n";
              break;
            }
            /*
            switch(grid_ptr->get_data_type()) {
              case DATA_INT:
                ss<<"(int*)";
                break;
              case DATA_FLOAT:
                ss<<"(float*)";
                break;
              case DATA_DOUBLE:
                ss<<"(double*)";
                break;
            }*/
            ss << "list_" << id;
            id++;

            char pos_i[3] = "oi";
            char pos_j[3] = "oj";
            char pos_k[3] = "ok";
            bitset<3> bit = grid_ptr->get_bitset();
            ss << "[calc_id2(" << pos_i[bit[2]] << ",";
            ss << pos_j[bit[1]] << ",";
            ss << pos_k[bit[0]] << ",S" << S_id << "_0,S" << S_id << "_1)]";
            S_id++;
          }
        }
        break;
      case 2:
        if (nd.type == TYPE_POW)
        {
          ss << "pow(" << child[0].str() << "," << child[1].str() << ")";
        }
        else
        {
          ss << "(" << child[0].str() << ")" << nd.sy << "(" << child[1].str() << ")";
        }
        break;
      }

      return;
    }

    void change_string_with_op(stringstream &ss, string in, const NodeDesc &nd)
    {
      string new_str1, new_str2, new_str;
      switch (nd.type)
      {
      // Central difference operator
      case TYPE_DXC:
        new_str1 = replace_string(in, "i,", "1+i,");
        new_str2 = replace_string(in, "i,", "-1+i,");
        ss << "0.5*((" << new_str1 << ")-(" << new_str2 << "))";
        break;
      case TYPE_DYC:
        new_str1 = replace_string(in, "j,", "1+j,");
        new_str2 = replace_string(in, "j,", "-1+j,");
        ss << "0.5*((" << new_str1 << ")-(" << new_str2 << "))";
        break;
      case TYPE_DZC:
        new_str1 = replace_string(in, "k,", "1+k,");
        new_str2 = replace_string(in, "k,", "-1+k,");
        ss << "0.5*((" << new_str1 << ")-(" << new_str2 << "))";
        break;

      // average operator
      case TYPE_AXB:
        new_str = replace_string(in, "i,", "-1+i,");
        ss << "0.5*((" << in << ")+(" << new_str << "))";
        break;
      case TYPE_AXF:
        new_str = replace_string(in, "i,", "1+i,");
        ss << "0.5*((" << in << ")+(" << new_str << "))";
        break;
      case TYPE_AYB:
        new_str = replace_string(in, "j,", "-1+j,");
        ss << "0.5*((" << in << ")+(" << new_str << "))";
        break;
      case TYPE_AYF:
        new_str = replace_string(in, "j,", "1+j,");
        ss << "0.5*((" << in << ")+(" << new_str << "))";
        break;
      case TYPE_AZB:
        new_str = replace_string(in, "k,", "-1+k,");
        ss << "0.5*((" << in << ")+(" << new_str << "))";
        break;
      case TYPE_AZF:
        new_str = replace_string(in, "k,", "1+k,");
        ss << "0.5*((" << in << ")+(" << new_str << "))";
        break;

      // difference operator
      case TYPE_DXB:
        new_str = replace_string(in, "i,", "-1+i,");
        ss << "1.0*((" << in << ")-(" << new_str << "))";
        break;
      case TYPE_DXF:
        new_str = replace_string(in, "i,", "1+i,");
        ss << "1.0*((" << new_str << ")-(" << in << "))";
        break;
      case TYPE_DYB:
        new_str = replace_string(in, "j,", "-1+j,");
        ss << "1.0*((" << in << ")-(" << new_str << "))";
        break;
      case TYPE_DYF:
        new_str = replace_string(in, "j,", "1+j,");
        ss << "1.0*((" << new_str << ")-(" << in << "))";
        break;
      case TYPE_DZB:
        new_str = replace_string(in, "k,", "-1+k,");
        ss << "1.0*((" << in << ")-(" << new_str << "))";
        break;
      case TYPE_DZF:
        new_str = replace_string(in, "k,", "1+k,");
        ss << "1.0*((" << new_str << ")-(" << in << "))";
        break;

      // abs operator
      case TYPE_ABS:
        ss << "fabs"
           << "(" << in << ")";
        break;

      // other default monocular operator
      default:
        ss << nd.sy << "(" << in << ")";
        break;
      }
    }

    //******************* ECNU EDITED BEGIN *******************//
    void ecnu_change_string_with_op(stringstream &ss, string in1, string in2, const NodeDesc &nd)
    {
      switch (nd.type)
      {
      // Central difference operator
      case TYPE_DXC:
      case TYPE_DYC:
      case TYPE_DZC:
        ss << "0.5*((" << in1 << ")-(" << in2 << "))";
        break;

      // average operator
      case TYPE_AXB:
      case TYPE_AXF:
      case TYPE_AYB:
      case TYPE_AYF:
      case TYPE_AZB:
      case TYPE_AZF:
        ss << "0.5*((" << in1 << ")+(" << in2 << "))";
        break;

      // difference operator
      case TYPE_DXB:
      case TYPE_DXF:
      case TYPE_DYB:
      case TYPE_DYF:
      case TYPE_DZB:
      case TYPE_DZF:
        ss << "1.0*((" << in1 << ")-(" << in2 << "))";
        break;
      }
    }
    //******************* ECNU EDITED END *******************//

    // replace all old_str in string in by new_str
    string replace_string(string &in, const string &old_str, const string &new_str)
    {
      string out = in;
      // use replace is not efficient, should be optimized later
      for (string::size_type i = 0; (i = out.find(old_str, i)) != string::npos;)
      {
        out.replace(i, old_str.length(), new_str);
        i += new_str.length();
      }
      return out;
    }

    void tree_to_string_stack(NodePtr A, stringstream &ss)
    {
      const NodeDesc &nd = get_node_desc(A->type());

      if (A->has_data() || !nd.ew || A->need_update())
      {
        if (A->is_seqs_scalar())
          ss << "S";
        else
        {
          ss << "A" << A->get_bitset();
        }
        ss << A->get_data_type();

        // if (A->need_update()) ss<<nd.sy;
        return;
      }

      for (int i = 0; i < A->input_size(); i++)
      {
        tree_to_string_stack(A->input(i), ss);
      }
      ss << nd.sy;

      return;
    }

    void code_add_function_signature(stringstream &code, size_t &hash)
    {
      code << "extern \"C\" {\nvoid kernel_" << hash;
      code << "(void** &list, int size) {\n";
    }

    void code_add_function_signature_with_op(stringstream &code, stringstream &sw_code, stringstream &host_code, stringstream &slave_code, size_t &hash, stringstream &ss1)
    {
      // code<<"//Feature-code:"<<ss1.str()<<"\n";

      // code<<"#include <array>\n\n";
      // code<<"typedef std::array<int, 3> oa_int3;\n\n";
      code << "#include \"math.h\"\n";
      code << "#include \"stdlib.h\"\n";
      code << "#include \"stdio.h\"\n";

      code << "typedef int oa_int3[3];\n";

      code << "#define min(a,b) ((a)<(b))?(a):(b)\n";
      code << "#define BLOCK_NUM 32\n";
      code << "#define calc_id2(i,j,k,S0,S1) ((k)*(S0)*(S1)+(j)*(S0)+(i))\n\n";

      code << "#ifndef SUNWAY\nextern \"C\" {\n#endif\n";
      // code<<"#define calc_id2(i,j,k,S0,S1) ((k)*(S0)*(S1)+(j)*(S0)+(i))\n";
      // code<<"void kernel_"<<hash;
      // code<<"(void** &list, int o) {\n";
      //******************* SQX EDITIED BEGIN *******************//
      sw_code << "//Feature-sw_code:" << ss1.str() << "\n";
      sw_code << "#include \"math.h\"\n";
      sw_code << "#include \"stdlib.h\"\n";
      sw_code << "#include \"stdio.h\"\n";
      sw_code << "#include \"common.h\"\n\n";
      sw_code << "extern \"C\" {\n";
      sw_code << "  void kernel_host_" << hash << "(open_array *oa,int o);\n}\n";

      sw_code << "#ifndef SUNWAY\nextern \"C\" {\n#endif\n";
      sw_code << "void kernel_sw_" << hash;
      sw_code << "(void** &list, int o) {\n";

      sw_code << "  open_array oa;\n";
      sw_code << "  oa.list = list;\n";
      sw_code << "  oa.o = o;\n";
      sw_code << "  kernel_host_" << hash << "(&oa,oa.o);\n";

      host_code << "#include \"math.h\"\n";
      host_code << "#include \"stdlib.h\"\n";
      host_code << "#include \"stdio.h\"\n";
      host_code << "#include <crts.h>\n";
      host_code << "#include \"common.h\"\n";
      host_code << "extern SLAVE_FUN(kernel_slave_" << hash << ")(void *);\n\n";
      host_code << "void kernel_host_" << hash << "(open_array *oa,int o) {\n";
      // SW TEST CODE
      // host_code<<"  printf(\"enter kernel_host" << hash << "!\\n\");\n";
      // SW TEST CODE

      host_code << "  CRTS_athread_spawn(kernel_slave_" << hash << ", oa);\n";
      host_code << "  CRTS_athread_join();\n}\n";

      slave_code << "#include <simd.h>\n";
      slave_code << "#include \"math.h\"\n";
      slave_code << "#include \"stdlib.h\"\n";
      slave_code << "#include \"stdio.h\"\n";
      slave_code << "#include \"string.h\"\n";
      slave_code << "#include \"slave.h\"\n";
      slave_code << "#include \"common.h\"\n";
      slave_code << "#include \"assert.h\"\n";
      slave_code << "#include  <math_cxl_9cg.h>\n\n"; // ECNU addition

      slave_code << "extern __thread_local  char MEM[131072];\n";
      slave_code << "void kernel_slave_" << hash << "(open_array *oa) {\n";
      slave_code << "  int my_id;\n";
      slave_code << "  volatile open_array slave_oa;\n";
      slave_code << "  my_id = CRTS_smng_get_tid();\n";
      // SW TEST CODE
      // slave_code<<"  if(my_id==0) {\n";
      // slave_code<<"    printf(\"enter kernel_slave" << hash << "!\\n\");\n  }\n";
      // SW TEST CODE
      slave_code << "  CRTS_dma_get(&slave_oa, oa, sizeof(open_array));\n";
      //******************* SQX EDITIED END *******************//
    }

    void code_add_const(stringstream &__code_const, stringstream &slave_code,
                        vector<int> &int_id, vector<int> &float_id, vector<int> &double_id)
    {
      slave_code << "\n";
      __code_const << "\n";
      for (int i = 0; i < int_id.size(); i++)
      {
        slave_code << "  const int I_" << i << " = ((int*)slave_oa.list[" << int_id[i] << "])[0];\n";
        __code_const << "  const int I_" << i << " = ((int*)list[" << int_id[i] << "])[0];\n";
      }
      for (int i = 0; i < float_id.size(); i++)
      {
        slave_code << "  const float F_" << i << " = ((float*)slave_oa.list[" << float_id[i] << "])[0];\n";
        __code_const << "  const float F_" << i << " = ((float*)list[" << float_id[i] << "])[0];\n";
      }
      for (int i = 0; i < double_id.size(); i++)
      {
        slave_code << "  const double D_" << i << " = ((double*)slave_oa.list[" << double_id[i] << "])[0];\n";
        __code_const << "  const double D_" << i << " = ((double*)list[" << double_id[i] << "])[0];\n";
      }
      slave_code << "\n";
      __code_const << "\n";
    }

    void code_add_function(stringstream &code,
                           stringstream &__code, DATA_TYPE dt, int &id)
    {

      code << "  for (int i = 0; i < size; i++) {\n";
      switch (dt)
      {
      case DATA_INT:
        code << "    ((int*)(list[" << id << "]))[i] = ";
        break;
      case DATA_FLOAT:
        code << "    ((float*)(list[" << id << "]))[i] = ";
        break;
      case DATA_DOUBLE:
        code << "    ((double*)(list[" << id << "]))[i] = ";
        break;
      }
      code << __code.str() << ";\n  }\n  return ;\n}}";
    }
    /*
        void code_add_calc_outside(stringstream& code,
          stringstream& __code, DATA_TYPE dt, int& id, int& S_id) {

          code<<"  oa_int3* oa_int3_p = (oa_int3*)(list["<<id + 1<<"]);\n";
          for (int i = 0; i <= S_id; i++) {
            code<<"  const oa_int3 &S"<<i<<" = oa_int3_p["<<i<<"];\n";
            code<<"  const int S"<<i<<"_0 = oa_int3_p["<<i<<"][0];\n";
            code<<"  const int S"<<i<<"_1 = oa_int3_p["<<i<<"][1];\n";
          }
          code<<"\n";
          code<<"  const oa_int3 &lbound = oa_int3_p["<<S_id + 1<<"];\n";
          code<<"  const oa_int3 &rbound = oa_int3_p["<<S_id + 2<<"];\n";
          code<<"  const oa_int3 &sp = oa_int3_p["<<S_id + 3<<"];\n\n";

          string ans_type[3];
          ans_type[DATA_INT] = "(int*)";
          ans_type[DATA_FLOAT] = "(float*)";
          ans_type[DATA_DOUBLE] = "(double*)";

          // lbound[2]
          code<<"  if (lbound[2]) {\n";
          code<<"    for (int k = o; k < o + lbound[2]; k++) {\n";
          code<<"      for (int j = o; j < o + sp[1]; j++) {\n";
          code<<"      #pragma simd\n";
          code<<"      #pragma clang loop vectorize(assume_safety)\n";
          code<<"      #pragma clang loop interleave(enable)\n";
          code<<"      #pragma clang loop vectorize_width(8) interleave_count(1)\n";
          code<<"        for (int i = o; i < o + sp[0]; i++) {\n";
          code<<"          ("<<ans_type[dt]<<"(list["<<id<<"]))[calc_id2(i,j,k,S"
                           <<S_id<<"_0,S"<<S_id<<"_1)] = "<<__code.str()<<";\n";
          code<<"        }\n";
          code<<"      }\n";
          code<<"    }\n";
          code<<"  }\n\n";

          // rbound[2]
          code<<"  if (rbound[2]) {\n";
          code<<"    for (int k = o + sp[2] - rbound[2]; k < o + sp[2]; k++) {\n";
          code<<"      for (int j = o; j < o + sp[1]; j++) {\n";
          code<<"      #pragma simd\n";
          code<<"      #pragma clang loop vectorize(assume_safety)\n";
          code<<"      #pragma clang loop interleave(enable)\n";
          code<<"      #pragma clang loop vectorize_width(8) interleave_count(1)\n";
          code<<"        for (int i = o; i < o + sp[0]; i++) {\n";
          code<<"          ("<<ans_type[dt]<<"(list["<<id<<"]))[calc_id2(i,j,k,S"
                           <<S_id<<"_0,S"<<S_id<<"_1)] = "<<__code.str()<<";\n";
          code<<"        }\n";
          code<<"      }\n";
          code<<"    }\n";
          code<<"  }\n\n";


          // lbound[1]
          code<<"  if (lbound[1]) {\n";
          code<<"    for (int k = o; k < o + sp[2]; k++) {\n";
          code<<"      for (int j = o; j < o + lbound[1]; j++) {\n";
          code<<"      #pragma simd\n";
          code<<"      #pragma clang loop vectorize(assume_safety)\n";
          code<<"      #pragma clang loop interleave(enable)\n";
          code<<"      #pragma clang loop vectorize_width(8) interleave_count(1)\n";
          code<<"        for (int i = o; i < o + sp[0]; i++) {\n";
          code<<"          ("<<ans_type[dt]<<"(list["<<id<<"]))[calc_id2(i,j,k,S"
                           <<S_id<<"_0,S"<<S_id<<"_1)] = "<<__code.str()<<";\n";
          code<<"        }\n";
          code<<"      }\n";
          code<<"    }\n";
          code<<"  }\n\n";

          // rbound[1]
          code<<"  if (rbound[1]) {\n";
          code<<"    for (int k = o; k < o + sp[2]; k++) {\n";
          code<<"      for (int j = o + sp[1] - rbound[1]; j < o + sp[1]; j++) {\n";
          code<<"      #pragma simd\n";
          code<<"      #pragma clang loop vectorize(assume_safety)\n";
          code<<"      #pragma clang loop interleave(enable)\n";
          code<<"      #pragma clang loop vectorize_width(8) interleave_count(1)\n";
          code<<"        for (int i = o; i < o + sp[0]; i++) {\n";
          code<<"          ("<<ans_type[dt]<<"(list["<<id<<"]))[calc_id2(i,j,k,S"
                           <<S_id<<"_0,S"<<S_id<<"_1)] = "<<__code.str()<<";\n";
          code<<"        }\n";
          code<<"      }\n";
          code<<"    }\n";
          code<<"  }\n\n";

          // lbound[0]
          code<<"  if (lbound[0]) {\n";
          code<<"    for (int k = o; k < o + sp[2]; k++) {\n";
          code<<"      for (int j = o; j < o + sp[1]; j++) {\n";
          code<<"        for (int i = o; i < o + lbound[0]; i++) {\n";
          code<<"          ("<<ans_type[dt]<<"(list["<<id<<"]))[calc_id2(i,j,k,S"
                           <<S_id<<"_0,S"<<S_id<<"_1)] = "<<__code.str()<<";\n";
          code<<"        }\n";
          code<<"      }\n";
          code<<"    }\n";
          code<<"  }\n\n";

          // rbound[0]
          code<<"  if (rbound[0]) {\n";
          code<<"    for (int k = o; k < o + sp[2]; k++) {\n";
          code<<"      for (int j = o; j < o + sp[1]; j++) {\n";
          code<<"        for (int i = o + sp[0] - rbound[0]; i < o + sp[0]; i++) {\n";
          code<<"          ("<<ans_type[dt]<<"(list["<<id<<"]))[calc_id2(i,j,k,S"
                           <<S_id<<"_0,S"<<S_id<<"_1)] = "<<__code.str()<<";\n";
          code<<"        }\n";
          code<<"      }\n";
          code<<"    }\n";
          code<<"  }\n\n";

          code<<"  return ;\n}}";

        }
        */

    void code_add_calc_inside(stringstream &code, stringstream &__code_const,
                              stringstream &sw_code, stringstream &slave_code, size_t &hash,
                              stringstream &__code, stringstream &__point, stringstream &__point_in, stringstream &__point_out,
                              vector<int> &int_id, vector<int> &float_id, vector<int> &double_id,
                              stringstream &__sw_point, DATA_TYPE dt, int &id, int &S_id, stringstream &ss1,
                              NodePtr expression_tree_root)
    {

      code << "void kernel_" << hash;
      code << "(void** &list, int o) {\n";
      code << "  //o = 1;//temp wangdong\n";
      code << "  oa_int3* oa_int3_p = (oa_int3*)(list[" << id + 1 << "]);\n\n";

      code << __code_const.str();

      code << __point.str();
      switch (dt)
      {
      case DATA_INT:
        code << "  int *list_" << id << ";  list_" << id << " = (int *) list[" << id << "];\n";
        break;
      case DATA_FLOAT:
        code << "  float *list_" << id << ";  list_" << id << " = (float *) list[" << id << "];\n";
        break;
      case DATA_DOUBLE:
        code << "  double *list_" << id << ";  list_" << id << " = (double *) list[" << id << "];\n";
        break;
      }

      code << "\n";
      code << "  const oa_int3 &lbound = oa_int3_p[" << S_id + 1 << "];\n";
      code << "  const oa_int3 &rbound = oa_int3_p[" << S_id + 2 << "];\n";
      code << "  const oa_int3 &sp = oa_int3_p[" << S_id + 3 << "];\n\n";

      for (int i = 0; i <= S_id; i++)
      {
        code << "  const int S" << i << "_0 = oa_int3_p[" << i << "][0];  ";
        code << "  const int S" << i << "_1 = oa_int3_p[" << i << "][1];\n";
      }

      code << "  int ist=o ; ";
      code << "  int ied=o + sp[0] ;\n";
      code << "  int jst=o ; ";
      code << "  int jed=o + sp[1] ;\n";
      code << "  int kst=o ; ";
      code << "  int ked=o + sp[2] ;\n\n";

      code << "  /*for (int kk = kst; kk< ked+BLOCK_NUM; kk += BLOCK_NUM)*/{\n";
      code << "    //int kend=min(kk+BLOCK_NUM,ked);\n";
      code << "    /*for (int jj = jst; jj< jed+BLOCK_NUM; jj += BLOCK_NUM)*/{\n";
      code << "      //int jend=min(jj+BLOCK_NUM,jed);\n";
      code << "      /*for (int ii = ist; ii< ied+BLOCK_NUM; ii += BLOCK_NUM)*/{\n";
      code << "        //int iend=min(ii+BLOCK_NUM,ied);\n";
      code << "        for (int k = kst; k < ked; k++) {\n";
      code << "          for (int j = jst; j < jed; j++) {\n";
      code << "            #pragma simd\n";
      code << "            #pragma clang loop vectorize(assume_safety)\n";
      code << "            #pragma clang loop interleave(enable)\n";
      code << "            #pragma clang loop vectorize_width(8) interleave_count(1)\n";
      code << "            for (int i = ist; i < ied ;i++){\n";

      code << "              list_" << id << "[calc_id2(i,j,k,S" << S_id << "_0,S" << S_id << "_1)] = ";
      code << __code.str();
      code << ";\n            }\n          }\n        }\n      }\n    }\n  }\n";

      // code<<__code.str()<<";\n   printf(\"##:%d %d %d\\n\", o, o + lbound[2], o + sp[2] - rbound[2]);  \n  }\n    }\n  }\n  return ;\n}}";

      // code<<"  return ;\n}}\n\n";
      code << "  return ;\n}\n#ifndef SUNWAY\n}\n#endif\n";

      std::stringstream __code_replaced, __code_declare, __code_free;
      vector<ScalarInfo> scalarInfoVec;
      vector<listInfo> infoVec;
      vector<listInfo> infoVec_reduced;
      getScalarInfoFromString(__code, scalarInfoVec);
      getInfoFromString(__code, infoVec);
      std::map<int, std::string> dtMap;
      processInfo(infoVec, infoVec_reduced);
      generateCode(infoVec, __code, __code_replaced);
      getDtFromString(__point, dtMap);

      std::stringstream code_athread_o, code_athread_k, code_athread_j;

      generateAthread('o', infoVec_reduced, dtMap, code_athread_o);

      generateAthread('k', infoVec_reduced, dtMap, code_athread_k);

      generateAthread('j', infoVec_reduced, dtMap, code_athread_j);

      bool hasZ = getIsFromString(ss1);

      bool exist_math_operator = ecnu_is_there_a_math_operator(expression_tree_root); //whether the expression tree has a math operator: ECNU
      // exist_math_operator = false; //generate original kernel: ECNU
      //******************* ECNU EDITED BEGIN *******************//
      std::stringstream main_expression;  //主计算表达式
      int tmp_id = -1;  //记录数学算子数量
      int scalar_id = 0; // 记录常量数量
      int list_id = 0;  //记录变量数量
      std::stack<NodePtr> math_operator_stack;  // 用栈记录数学算子，下层的数学算子被优先计算
      std::vector<std::string> math_subexpression(100); //100是随便定的，需仔细考虑后修改
      std::unordered_map<int, int> tmp_id_map;  // 记录节点编号和数学算子中间变量编号的映射
      if (exist_math_operator) {
        std::cout << "ECNU part is working." << std::endl;
        std::vector<ScalarInfo>::const_iterator scalar_iter = scalarInfoVec.begin();
        std::vector<listInfo>::const_iterator list_iter = infoVec.begin();
        std:string slave_code_replaced = __code_replaced.str(); // 从核的计算代码，不含数学算子计算
        int start_position_to_find_variable = 0;
        ecnu_generate_slave_calculation_code(expression_tree_root, main_expression, tmp_id, scalar_id, list_id, math_operator_stack, math_subexpression, 
                                            tmp_id_map, scalar_iter, list_iter, slave_code_replaced, start_position_to_find_variable);   //整体计算式
        // std::cout << "ecnu_generate_slave_calculation_code has done." << std::endl;
      }
      //******************* ECNU EDITED END *******************//

      // generateDeclare(infoVec_reduced, dtMap, __code_declare);
      // generateDeclare(infoVec_reduced, dtMap, __code_declare, hasZ);
      generateDeclare(infoVec_reduced, dtMap, __code_declare, hasZ, exist_math_operator, tmp_id);  //ECNU
      generateFree(infoVec_reduced, __code_free,exist_math_operator,tmp_id);

      slave_code << "  //o = 1;//temp wangdong\n";
      slave_code << "  int o = slave_oa.o;\n";
      slave_code << "  oa_int3* oa_int3_p = (oa_int3*)(slave_oa.list[" << id + 1 << "]);\n";
      for (int i = 0; i <= S_id; i++)
      {
        // code<<"  const oa_int3 &S"<<i<<" = oa_int3_p["<<i<<"];\n";
        slave_code << "  const int S" << i << "_0 = oa_int3_p[" << i << "][0];  ";
        slave_code << "  const int S" << i << "_1 = oa_int3_p[" << i << "][1];\n";
      }
      slave_code << "\n";

      slave_code << "  oa_int3 lbound, rbound, sp;\n";
      for (int i = 0; i <= 2; i++)
      {
        slave_code << "  lbound[" << i << "] = oa_int3_p[" << S_id + 1 << "][" << i << "];  ";
      }
      slave_code << "\n";
      for (int i = 0; i <= 2; i++)
      {
        slave_code << "  rbound[" << i << "] = oa_int3_p[" << S_id + 2 << "][" << i << "];  ";
      }
      slave_code << "\n";
      for (int i = 0; i <= 2; i++)
      {
        slave_code << "  sp[" << i << "] = oa_int3_p[" << S_id + 3 << "][" << i << "];  ";
      }
      slave_code << "\n\n";
      //******************* SQX EDITIED END *******************//
      //******************* MINGZHEN EDITIED BEGIN *******************//
      std::string resultDatatype;
      switch (dt)
      {
      case DATA_INT:
        resultDatatype = "int";
        break;
      case DATA_FLOAT:
        resultDatatype = "float";
        break;
      case DATA_DOUBLE:
        resultDatatype = "double";
        break;
      }
      //******************* MINGZHEN EDITIED END *******************//

      //******************* SQX EDITIED BEGIN *******************//
      slave_code << __sw_point.str();
      switch (dt)
      {
      case DATA_INT:
        slave_code << "  int *list_" << id << ";  list_" << id << " = (int *) slave_oa.list[" << id << "];\n";
        break;
      case DATA_FLOAT:
        slave_code << "  float *list_" << id << ";  list_" << id << " = (float *) slave_oa.list[" << id << "];\n";
        break;
      case DATA_DOUBLE:
        slave_code << "  double *list_" << id << ";  list_" << id << " = (double *) slave_oa.list[" << id << "];\n";
        break;
      }

      sw_code << "  return ;\n}\n";
      sw_code << "#ifndef SUNWAY\n}\n#endif\n";

      slave_code << "  int ist=o ; ";
      slave_code << "  int ied=o + sp[0] ;\n";
      slave_code << "  int jst=o ; ";
      slave_code << "  int jed=o + sp[1] ;\n";
      slave_code << "  int kst=o ; ";
      slave_code << "  int ked=o + sp[2] ;\n";
      slave_code << "  int i, j, k;\n";
      //******************* SQX EDITIED END *******************//

      //******************* MINGZHEN EDITIED BEGIN *******************//
      slave_code << __code_declare.str(); // 定义变量
      if (!hasZ)
      {
        // slave_code<<"if(my_id >= SLAVES) return;\n";
      }
      // slave_code<< "  " << resultDatatype << "* ldm_ptr_result = ldm_malloc(sizeof(" << resultDatatype << ") * (SEG_SIZE)); \n";
      slave_code << "  " << resultDatatype << "* ldm_ptr_result = (" << resultDatatype << "*)ldm_ptr_result__; \n";

      //******************* ECNU EDITED BEGIN *******************//
      if (exist_math_operator) {
        slave_code << "  " << resultDatatype << "* ldm_ptr_tmp = (" << resultDatatype << "*)ldm_ptr_tmp__; \n";
        for (int i = 0; i <= tmp_id; ++i) {
          slave_code << "  " << resultDatatype << "* ldm_ptr_tmp_" << i << " = (" << resultDatatype << "*)ldm_ptr_tmp_" << i << "__; \n";
        }
      }
      //******************* ECNU EDITED END *******************//

      slave_code << "for (i_outer = ist; i_outer < ied; i_outer += SEG_SIZE){\n";
      slave_code << "i_size = ((ied - i_outer) > SEG_SIZE) ? SEG_SIZE : (ied - i_outer);\n";

      slave_code << code_athread_o.str(); // i维循环
// deprecated, because that we have to optimize 32*32*50 input matrix
#if 0
        slave_code<<"  for (k = kst; k < ked; k++) {\n";
        slave_code<<code_athread_k.str();
        slave_code<<"    for (j = jst+my_id; j < jed; j+=64) {\n";
#endif
#if 1
      slave_code << "  for (cnt_jk = slave_bgn; cnt_jk < slave_end; cnt_jk++) {\n";
      slave_code << "    j = cnt_jk/(ked-kst) + jst; \n";
      slave_code << "    k = cnt_jk%(ked-kst) + kst; \n";
      slave_code << "    const int cycle4xyo = (j-xyo_y_bgn)*(i_size+2*o);\n";
#endif
      slave_code << code_athread_j.str(); // jk维循环

      //******************* ECNU EDITED BEGIN *******************//
      if (exist_math_operator) {
        int count = 0;
        int tmp_i = tmp_id;
        slave_code << "      //Calculate intermediate results of various mathematical operators\n";
        int input_num = 0;  //数学算子内部的数据数量
        while (!math_operator_stack.empty()) {    //各数学算子计算式
          std::cout << "Generating math part" << count << "." << std::endl;
          ++count;
          NodePtr math_operater = math_operator_stack.top();
          math_operator_stack.pop();
          const NodeDesc &math_operater_desc = get_node_desc(math_operater->type());
          std::string symbol = math_operater_desc.sy;   //数学算子的符号
          
          std::string expression = math_subexpression[tmp_i];   //数学算子内部的计算
          // std::cout << "expression: " << expression << std::endl;
          
          // 判断算子输入的数据个数
#if 0          
          int pos = expression.find("]");
          while (pos != std::string::npos) {
            ++input_num;
            pos = expression.find("]", pos + 1);
          }
#else
        input_num = std::count(expression.begin(), expression.end(), ']');
        // 定义正则表达式模式
          std::regex pattern("[IFD]_\\d+");

          // 使用 map 存储每个模式的出现次数
          std::map<std::string, int> counts;

          // 使用正则表达式匹配所有符合条件的模式
          for (std::sregex_iterator it(expression.begin(), expression.end(), pattern), end_it; it != end_it; ++it) {
              std::string match = (*it).str();
              counts[match]++;
          }
          // 输出结果
          for (const auto& [k, v] : counts) {
              input_num += v;
          }
          
#endif
          // std::cout << "input_num: " << input_num << std::endl;
          if (input_num == 0) { //对应{o,o,o}，具体内容有待确认
            slave_code << "      double one = 1.0;\n";
            slave_code << "      double *input = &one;\n";
            slave_code << "      v" << symbol << "(" << "input" << ", ldm_ptr_tmp_" << tmp_id_map[math_operater->get_id()] << ", i_size);\n";
          }
          else if (input_num == 1) {
            int input_name_len = expression.find("[");
            std::string input_name = expression.substr(0, input_name_len);
            // std::string input_offset = expression.substr(input_name_len + 1, expression.size() - input_name_len - 2);
            std::string input_offset, input;
            if (expression[input_name_len + 8] == ']') {
              input_offset = "None";
              input = input_name;
            }
            else {
              input_offset = expression.substr(input_name_len + 9, expression.size() - input_name_len - 10);
              input = input_name + "+" + input_offset;
            }
            // slave_code << "      i_inner = 0;\n";
            // make sure data is aligned
            if (input_offset == "None") {
              slave_code << "      v" << symbol << "(" << input << ", ldm_ptr_tmp_" << tmp_id_map[math_operater->get_id()] << ", i_size);\n";
            }
            else {
              slave_code << "      if ((" << input_offset << ") % 8 == 0) {\n";
              slave_code << "        v" << symbol << "(" << input << ", ldm_ptr_tmp_" << tmp_id_map[math_operater->get_id()] << ", i_size);\n";
              slave_code << "      }\n";
              slave_code << "      else {\n";
              /*
              PLAN A：
              单独处理不对齐部分，对齐部分直接使用信大库
              */
              // slave_code << "        offset = ((" << input_offset << ") / 8 + 1) * 8;\n";
              // slave_code << "        for (int align_i = " << input_offset << "; align_i < offset; ++align_i) {\n";
              // slave_code << "          ldm_ptr_tmp_" << tmp_id_map[math_operater->get_id()] << "[align_i - (" << input_offset << ")] = " << symbol << "(" << input_name << "[align_i]);\n";
              // slave_code << "        }\n";
              // // slave_code << "        v" << symbol << "(" << input_name << " + offset, ldm_ptr_tmp_" << tmp_id_map[math_operater->get_id()] << " + offset - " << input_offset << ", i_size - offset + " << input_offset << ");\n"; // wrong!
              // slave_code << "        v" << symbol << "(" << input_name << " + offset, ldm_ptr_tmp_" << tmp_id_map[math_operater->get_id()] << " + offset, i_size - offset + " << input_offset << ");\n";
              
              /*
              PLAN B：
              复制全部数据至对齐LDM空间
              */
              slave_code << "        for (i_inner = 0; i_inner < i_size; i_inner++) {\n";
              slave_code << "          ldm_ptr_tmp[i_inner] = " << input_name << "[i_inner+" << input_offset << "];\n";
              slave_code << "        }\n";
              slave_code << "        v" << symbol << "(ldm_ptr_tmp, ldm_ptr_tmp_" << tmp_id_map[math_operater->get_id()] << ", i_size);\n";
              slave_code << "      }\n";
            }
          }
          else {
            slave_code << "      for (i_inner = 0; i_inner < i_size; i_inner++) {\n";
            slave_code << "        ldm_ptr_tmp[i_inner] = " << expression << ";\n";
            slave_code << "      }\n";
            slave_code << "      v" << symbol << "(ldm_ptr_tmp, ldm_ptr_tmp_" << tmp_id_map[math_operater->get_id()] << ", i_size);\n";
          }
          --tmp_i;
          input_num = 0;
        }
        std::string main_expr = main_expression.str();
#if 0          
          int pos = main_expr.find("]");
          while (pos != std::string::npos) {
            ++input_num;
            pos = main_expr.find("]", pos + 1);
          }
#else
        input_num = std::count(main_expr.begin(), main_expr.end(), ']');
        // 定义正则表达式模式
          std::regex pattern("[IFD]_\\d+");

          // 使用 map 存储每个模式的出现次数
          std::map<std::string, int> counts;

          // 使用正则表达式匹配所有符合条件的模式
          for (std::sregex_iterator it(main_expr.begin(), main_expr.end(), pattern), end_it; it != end_it; ++it) {
              std::string match = (*it).str();
              counts[match]++;
          }
          // 输出结果
          for (const auto& [k, v] : counts) {
              input_num += v;
          }
          
#endif
        if (input_num == 1) {
          int input_name_len = main_expr.find("[");
          std::string input_name = main_expr.substr(0, input_name_len);
          slave_code << "      //Calculate the overall expression result\n";
          slave_code << "      ldm_ptr_result = " << input_name << ";\n";
        }
        else {
          slave_code << "      //Calculate the overall expression result\n";
          slave_code << "      for (i_inner = 0; i_inner < i_size; i_inner++) {\n";
          slave_code << "        ldm_ptr_result[i_inner] = " << main_expression.str() << ";\n";
          slave_code << "      }\n";
        }
      }
      else {
        slave_code << "      for (i_inner = 0; i_inner < i_size; i_inner++) {\n";
        slave_code << "        ldm_ptr_result[i_inner] = " << __code_replaced.str() << ";\n";
        slave_code << "      }\n";
      }
      slave_code << "\n";
      
      // slave_code << "      for (i_inner = 0; i_inner < i_size; i_inner++) {\n";

      // slave_code << "        ldm_ptr_result[i_inner] = ";

      // slave_code << __code_replaced.str() << ";\n      }/*end for inner i*/\n";

      //******************* ECNU EDITED END *******************//

      slave_code << "      result_g_bgn = calc_id2(i_outer, j, k, S" << S_id << "_0, S" << S_id << "_1); \n";
      slave_code << "      result_g_size = i_size; \n";
      slave_code << "      CRTS_dma_put(list_" << id << "+result_g_bgn, ldm_ptr_result, sizeof(" << resultDatatype << ")*result_g_size); \n";
      // slave_code<< "    }\n  }\n";
      slave_code << "    }/*end for cnt_jk*/\n";
      slave_code << "    }/*end for outer i*/\n";
      slave_code << __code_free.str() << "}\n";
      //******************* MINGZHEN EDITIED END *******************//
    }

    //******************* ECNU EDITED BEGIN *******************//
    
    // To check if there is a math operator in the expression tree
    bool ecnu_is_there_a_math_operator(NodePtr A) {
      if (A->has_data()) return false;
      const NodeDesc &nd = get_node_desc(A->type());
      if (nd.is_math_operater == true) return true;
      for (int i = 0; i < A->input_size(); i++)
      {
        if (ecnu_is_there_a_math_operator(A->input(i)) == true) return true;
      }
      return false;
    }

    // =======================================================
    // Traverse the expression tree to generate slave core calculation formula
    // Replace the math operator with ldm_ptr_tmp(tmp_id) and push the math operator onto the stack
    // =======================================================
    // NodePtr A:                       the root of (sub)expression graph
    // expression:                      mathematical operator related expressions
    // tmp_id:                          math operator number
    // scalar_id:                       constant data number
    // list_id:                         array data number
    // math_operator_stack:             records the order in which mathematical operators appear
    // math_subexpression:              mathematical operator embedded expressions
    // tmp_id_map:                      mapping of node numbers and mathematical operator numbers
    // scalar_iter:                     scalar data iterator
    // list_iter:                       array data iterator
    // slave_code_replaced:             slave core compute cdoe
    // start_position_to_find_variable: start position to find variable
    void ecnu_generate_slave_calculation_code(NodePtr A, std::stringstream& expression, int& tmp_id, int& scalar_id, int& list_id,
                                              stack<NodePtr>& math_operator_stack, std::vector<std::string>& math_subexpression,
                                              std::unordered_map<int, int>& tmp_id_map,
                                              std::vector<ScalarInfo>::const_iterator& scalar_iter,
                                              std::vector<listInfo>::const_iterator& list_iter,
                                              std::string& slave_code_replaced,
                                              int& start_position_to_find_variable) {
      // get node description information
      const NodeDesc &nd = get_node_desc(A->type());
      // std::cout << nd.name << std::endl;

      // if it is a data node, find the corresponding data symbol from the original slave core code
      if (A->has_data()) {
        if (A->is_seqs_scalar()) {
          expression << "D_" << (scalar_iter + scalar_id)->getID;
          string cur = "D_" + to_string((scalar_iter + scalar_id)->getID);
          int st = slave_code_replaced.find(cur, start_position_to_find_variable) + cur.size();
          int ed = slave_code_replaced.find(")", st);
          start_position_to_find_variable = ed + 1;
          ++scalar_id;
        }
        else {
          expression << "ldm_ptr_" << (list_iter + list_id)->getID;
          string cur = "ldm_ptr_" + to_string((list_iter + list_id)->getID);
          int st = slave_code_replaced.find(cur, start_position_to_find_variable) + cur.size();
          int ed = slave_code_replaced.find("]", st);
          start_position_to_find_variable = ed + 1;
          string index = slave_code_replaced.substr(st, ed - st + 1);
          expression << index;
          ++list_id;
        }
        return;
      }

      // if it is a mathematical operator, use ldm_ptr_tmp(tmp_id) to represent the mathematical operator and record the relevant information
      if (nd.is_math_operater == true) {
        ++tmp_id;
        int id = tmp_id;
        expression << "ldm_ptr_tmp_" << tmp_id << "[i_inner]";
        tmp_id_map[A->get_id()] = tmp_id;
        // std::cout << "tmp_id_map[" << A->get_id() <<"] = " << tmp_id << std::endl;
        math_operator_stack.push(A);
        std::stringstream child;
        ecnu_generate_slave_calculation_code(A->input(0), child, tmp_id, scalar_id, list_id, math_operator_stack, math_subexpression, 
                                            tmp_id_map, scalar_iter, list_iter, slave_code_replaced, start_position_to_find_variable);  //目前只考虑单目数学算子
        math_subexpression[id] = child.str();
        return;
      }

      // handle child nodes of other nodes except data nodes and mathematical operators
      std::stringstream child[2];
      for (int i = 0; i < A->input_size(); i++) {
        ecnu_generate_slave_calculation_code(A->input(i), child[i], tmp_id, scalar_id, list_id, math_operator_stack, math_subexpression, 
                                            tmp_id_map, scalar_iter, list_iter, slave_code_replaced, start_position_to_find_variable);
      }

      // splice child node expressions based on the current operator
      switch (A->input_size()) {
      // stencil 相关计算代码生成逻辑未验证！！！
      case 1: //for monocular
        if (nd.type == TYPE_AXB || nd.type == TYPE_AXF || nd.type == TYPE_AYB ||
            nd.type == TYPE_AYF || nd.type == TYPE_AZB || nd.type == TYPE_AZF ||
            nd.type == TYPE_DXC || nd.type == TYPE_DYC || nd.type == TYPE_DZC || 
            nd.type == TYPE_DXB || nd.type == TYPE_DXF || nd.type == TYPE_DYB ||
            nd.type == TYPE_DYF || nd.type == TYPE_DZB || nd.type == TYPE_DZF) {
          string cur = "ldm_ptr_" + to_string((list_iter + list_id)->getID);
          int st = slave_code_replaced.find(cur, start_position_to_find_variable) + cur.size();
          int ed = slave_code_replaced.find("]", st);
          start_position_to_find_variable = ed + 1;
          string index = slave_code_replaced.substr(st, ed - st + 1);
          ++list_id;
          std::string bichild = cur + index;
          ecnu_change_string_with_op(expression, child[0].str(), bichild, nd);
        }
        else if (nd.type == TYPE_ABS) {
          expression << "fabs(" << child[0].str() << ")";
        }
        else {
          expression << nd.sy << "(" << child[0].str() << ")";
        }
        if (A->get_pos() != -1) {
          if (nd.type == TYPE_DXC || nd.type == TYPE_DYC || nd.type == TYPE_DZC || 
              nd.type == TYPE_DXB || nd.type == TYPE_DXF || nd.type == TYPE_DYB ||
              nd.type == TYPE_DYF || nd.type == TYPE_DZB || nd.type == TYPE_DZF) {  //由于是单目运算符，假设算子子树上的叶子节点的数据最大index为i，则分母index必为i+1
            expression << "/";
            expression << "ldm_ptr_" << (list_iter + list_id)->getID;
            string cur = "ldm_ptr_" + to_string((list_iter + list_id)->getID);
            int st = slave_code_replaced.find(cur) + cur.size();
            int ed = slave_code_replaced.find("]", st);
            string index = slave_code_replaced.substr(st, ed - st + 1);
            expression << index;
            ++list_id;
          }
        }
        break;
      case 2: //for binocular
        if (nd.type == TYPE_POW) {
          expression << "pow(" << child[0].str() << "," << child[1].str() << ")";
        }
        else {
          expression << "(" << child[0].str() << ")" << nd.sy << "(" << child[1].str() << ")";
        }
        break;
      }

      return;
    }

    //******************* ECNU EDITED END *******************//

  }
}

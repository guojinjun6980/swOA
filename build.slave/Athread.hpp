      
//******************* MINGZHEN EDITIED BEGIN *******************//
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <algorithm>  
#include <iostream>
#include <sstream>
#include <string>
#include "utils/my_vector.h"
#include <map>

//code<<"#define calc_id2(i,j,k,S0,S1) ((k)*(S0)*(S1)+(j)*(S0)+(i))\n";
//#define XYO_TO_XYZ

//#define OPT_OYO
#define OPT_OOZ

// OPT_OYZ maybe wrong
//#define OPT_OYZ

typedef struct ScalarInfo
{
  int bgn, end; // scalar在表达式中开始、结束的位置
  int getID;    // scalar归并后的编号
} ScalarInfo;
typedef struct listInfo
{
  int no, noS;  // list编号和S_id
  int off[3];   // i、j、k维的偏移量
  bool tag[3];  // i、j、k维分别有无
  int bgn, end; // list在表达式中开始、结束的位置
  int getID;    // list归并后的编号
} listInfo;

class findx {
public:
  findx(const listInfo &example){
    test = example;
  }

  listInfo GetTest() {return test;}

  bool operator()(listInfo &dValue) {
    if(dValue.no == test.no){
      assert(dValue.tag[0] == test.tag[0] && 
             dValue.tag[1] == test.tag[1] &&
             dValue.tag[2] == test.tag[2] );
      if(dValue.off[1] == test.off[1] && dValue.off[2] == test.off[2])
        return true;
      if(dValue.tag[0] == false && dValue.off[2] == test.off[2])
        return true;
      if(dValue.tag[0] == false && dValue.tag[1] == false)
        return true;
      
      return false;
    }
    else 
      return false;
  }

private: 
  listInfo test;
};

void displayInfo(listInfo &info, bool ifID){
  std::cout<<"no = "<<info.no<<"\n";
  std::cout<<"noS = "<<info.noS<<"\n";
  std::cout<<"off = "<<info.off[0]<<" "<<info.off[1]<<" "<<info.off[2]<<" "<<"\n";
  std::cout<<"tag = "<<info.tag[0]<<" "<<info.tag[1]<<" "<<info.tag[2]<<" "<<"\n";
  std::cout<<"bgn = "<<info.bgn<<"\n";
  std::cout<<"end = "<<info.end<<"\n"<<std::endl;
  if (ifID)
    std::cout<<"getID = "<<info.getID<<"\n"<<std::endl;
}

void deleteAllMark(std::string &s, const std::string &mark){  
  size_t nSize = mark.size();  
  while(1){  
    size_t pos = s.find(mark); 
    if(pos == std::string::npos)  
      return;  
    s.erase(pos, nSize);  
  }  
}  

void getDtFromString(const std::stringstream &point, std::map<int, std::string> &dt){
  std::string s(point.str());
  std::string spaceStr(" ");
  std::string listStr("*list_");
  std::string listDivStr(";");
  std::string listEndStr(";\n");

  deleteAllMark(s, spaceStr);
  //std::cout<<s<<std::endl;
  size_t findBgn, findEnd, findNo;
  findBgn = 0;
  
  while(1){
    findEnd = s.find(listStr, findBgn);
    if (findEnd == std::string::npos) break;

    findNo = s.find(listDivStr, findEnd);

    std::string tmpNo(s.substr(findEnd+listStr.size(), findNo - (findEnd+listStr.size())));
    std::string tmpStr(s.substr(findBgn, findEnd-findBgn));
    //std::cout<<findBgn<<"\t"<<findEnd<<std::endl;
  //std::cout<<atoi(tmpNo.c_str())<< " " <<tmpStr<<std::endl;
     
    dt.insert(std::pair<int, std::string>(atoi(tmpNo.c_str()), tmpStr));
    findBgn = s.find(listEndStr, findEnd) + listEndStr.size();
  }

  return;
}


bool isOperator(char ch){
  switch(ch){
    case'+':
    case'-':
    //case'*':
    //case'/':
        return true;
    default:
        return false;
  }
}

void calcPrefixValue(int &value, const std::string &s){
//std::cout<< "prefix "<<s<<std::endl;
  int tmp = 0;
  size_t nSize = s.size();
  char op = '+';
  for (size_t i = 0; i < nSize; i++){
    if (isOperator(s[i]))
      op = s[i];
    else if (isOperator(op)){
      int data = atoi(s.substr(i, 1).c_str());
    //std::cout<< "data= "<<data<<std::endl;
      switch (op){
        case '+':
          tmp += data;
          break;
        case '-':
          tmp -= data;
          break;
      }
      op = '+';
    }
            
  }
  value = tmp;
//std::cout<< "##tmp= "<<tmp<<std::endl;
  return;
}

void analyseOneList(std::string &list, listInfo &info){
  size_t findBgn, findEnd;
  findBgn = list.find("list_")+5;// +"list_".size()
  findEnd = list.find("[");
  info.no = atoi(list.substr(findBgn, findEnd-findBgn).c_str());
  
  //std::cout<<info.no<<std::endl;

  char ijk[] = "ijk";
  std::string findStr("calc_id2(");
  for (int cnt = 0; cnt < 3; cnt++){
    if (cnt == 0)
      findBgn = list.find(findStr, findBgn) + findStr.size();
    else {
      findBgn = findEnd;
      findBgn = list.find(",", findBgn);
      findBgn += 1;
    }
    findEnd = list.find(",", findBgn+1);
    findStr = list.substr(findBgn, findEnd-findBgn);
    //std::cout<<findBgn<<" "<<findEnd<<std::endl;
    //std::cout<<findStr<<std::endl;
    char i0 = findStr[findStr.size()-1];
    if (i0 != ijk[cnt]) {
      info.tag[cnt] = false;
      info.off[cnt] = -23333333;
    }
    else {
      info.tag[cnt] = true;
      info.off[cnt] = 0;
      assert(findStr.size() > 0);
      if (findStr.size() > 1){
        findStr.erase(findStr.size()-2, 2);
        //std::cout<<findStr<<std::endl;
        calcPrefixValue(info.off[cnt], findStr);
        //std::cout<<"info.off"<<cnt<<"= "<<info.off[cnt]<<std::endl;
      }
    }
  }
  // find S_id
  findBgn = list.find("S", findEnd) + 1;
  findEnd = list.find("_", findBgn);
  findStr = list.substr(findBgn, findEnd-findBgn);
  info.noS = atoi(findStr.c_str());

  return;
}

// 从主核版计算代码中获取scalar信息
void getScalarInfoFromString(const std::stringstream &code, std::vector<ScalarInfo> &info)
{
  std::string s(code.str());
  std::string spaceStr(" ");
  std::string ScalarStr("D_");
  std::string ScalarEndStr(")");

  deleteAllMark(s, spaceStr);
  // std::cout<<s<<std::endl;
  size_t findBgn, findEnd;
  findBgn = 0;

  while (1)
  {
    findBgn = s.find(ScalarStr, findBgn); // list开始位置
    if (findBgn == std::string::npos)
      break;
    findEnd = s.find(ScalarEndStr, findBgn); // list结束位置

    ScalarInfo tmpInfo;
    std::string tmpStr(s.substr(findBgn, findEnd - findBgn)); // 取list
    // std::cout<<findBgn<<"\t"<<findEnd<<std::endl;
    // std::cout<<tmpStr<<std::endl;

    tmpInfo.bgn = findBgn;
    tmpInfo.end = findEnd;
    tmpInfo.getID = atoi(s.substr(findBgn + 2, findEnd - findBgn - 2).c_str());
    info.push_back(tmpInfo);
    // displayInfo(tmpInfo, false);

    findBgn = findEnd;
  }
  return;
}

void getInfoFromString(const std::stringstream &code, std::vector<listInfo> &info){
  std::string s(code.str());
  std::string spaceStr(" ");
  std::string listStr("list_");
  std::string listEndStr("]");

  deleteAllMark(s, spaceStr);
  //std::cout<<s<<std::endl;
  size_t findBgn, findEnd;
  findBgn = 0;
  
  while(1){
    findBgn = s.find(listStr, findBgn);
    if (findBgn == std::string::npos) break;
    findEnd = s.find(listEndStr, findBgn);

    listInfo tmpInfo;
    std::string tmpStr(s.substr(findBgn, findEnd-findBgn+1));
    //std::cout<<findBgn<<"\t"<<findEnd<<std::endl;
  //std::cout<<tmpStr<<std::endl;
    
    tmpInfo.bgn = findBgn;
    tmpInfo.end = findEnd;
    analyseOneList(tmpStr, tmpInfo);
    info.push_back(tmpInfo);
    //displayInfo(tmpInfo, false);

    findBgn = findEnd;
  }

  return;
}

// 对重复的listInfo进行归并
void processInfo(std::vector<listInfo> &info, std::vector<listInfo> &info_reduced){
  std::vector<listInfo>::iterator t, i;
  int cnt;
  for(i = info.begin(); i != info.end(); i++){
    if(info_reduced.empty()){
      cnt = 0;
      i->getID = cnt;
      info_reduced.push_back(*i);
      cnt++;
    }
    else{
      //std::cout<<"not empty"<<std::endl;
      t = find_if(info_reduced.begin(), info_reduced.end(), findx(*i));
      if (t == info_reduced.end()){
        //std::cout<<"## cannot find it"<<std::endl;
        //cannot find info[i] in info_reduced[...]
        i->getID = cnt;
        info_reduced.push_back(*i);
        cnt++;
      }
      else{
        //std::cout<<"## find it"<<std::endl;
        //already find info[i] in info_reduced[...]
        i->getID = t->getID;
      }
    }
  }
  return;
}

// 生成等号后面的代码
void generateCode(const std::vector<listInfo> &info, 
                  const std::stringstream &code_in,
                  std::stringstream &code_out)
{
  std::string s(code_in.str());
  std::vector<listInfo>::const_iterator iter;
  int strBgn = 0;
  int strEnd = 0;
  for(iter = info.begin(); iter != info.end(); iter++){
    strEnd = iter->bgn - 1;
    code_out<<s.substr(strBgn, strEnd-strBgn+1);

        // {ooo}
        if ( (iter->tag[0] == false && iter->tag[1] == false && iter->tag[2] == false) ){
          code_out<< "1.0" ;
        }
        // {xoo}
        if ( (iter->tag[0] == true && iter->tag[1] == false && iter->tag[2] == false) ){
          code_out<< "ldm_ptr_" << iter->getID <<"[";
          //code_out<< "i+(" << iter->off[0] <<")]" ;
          code_out<< "i_inner+o+(" << iter->off[0] <<")]" ;
        }
        // deprecated, because that we have to optimize 32*32*50 input matrix
        #if 0
        // {xyo}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == false) ){
          code_out<< "ldm_ptr_" << iter->getID <<"[";
          //code_out<< "i+(" << iter->off[0] <<"+((j-jst)/SLAVES)*(ied-ist+2*o))]" ;
          code_out<< "i_inner+o+(" << iter->off[0] <<"+((j-jst)/SLAVES)*(i_size+2*o))]" ;
        }
        #endif
        #ifndef XYO_TO_XYZ
        // {xyo}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == false) ){
          code_out<< "ldm_ptr_" << iter->getID <<"[";
          //code_out<< "i+(" << iter->off[0] <<"+((j-jst)/SLAVES)*(ied-ist+2*o))]" ;
          code_out<< "i_inner+o+(" << iter->off[0] <<"+cycle4xyo)]" ;
        }
        #else
        // {xyo}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == false) ){
          code_out<< "ldm_ptr_" << iter->getID <<"[";
          //code_out<< "i+(" << iter->off[0] <<")]" ;
          code_out<< "i_inner+o+(" << iter->off[0] <<")]" ;
        }
        #endif


        //{xoz}
        if ( (iter->tag[0] == true && iter->tag[1] == false && iter->tag[2] == true) ){
          code_out<< "ldm_ptr_" << iter->getID <<"[";
          //code_out<< "i+(" << iter->off[0] <<")]" ;
          code_out<< "i_inner+o+(" << iter->off[0] <<")]" ;
        }
        // {xyz}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == true) ){
          code_out<< "ldm_ptr_" << iter->getID <<"[";
          //code_out<< "i+(" << iter->off[0] <<")]" ;
          code_out<< "i_inner+o+(" << iter->off[0] <<")]" ;
        }

        #ifndef OPT_OYO
        // don't need to replace
        // {oyo}
        if ( (iter->tag[0] == false && iter->tag[1] == true && iter->tag[2] == false) ){
           code_out<<s.substr(iter->bgn, iter->end - iter->bgn + 1);
        }
        #else
        if ( (iter->tag[0] == false && iter->tag[1] == true && iter->tag[2] == false) ){
          code_out<< "ldm_ptr_" << iter->getID <<"[";
          code_out<< "j+(" << iter->off[1] <<")]" ;
        }
        #endif

        #ifndef OPT_OOZ
        // don't need to replace
        // {ooz}
        if ( (iter->tag[0] == false && iter->tag[1] == false && iter->tag[2] == true) ){
           code_out<<s.substr(iter->bgn, iter->end - iter->bgn + 1);
        }
        #else
        if ( (iter->tag[0] == false && iter->tag[1] == false && iter->tag[2] == true) ){
          code_out<< "ldm_ptr_" << iter->getID <<"[";
          code_out<< "k+(" << iter->off[2] <<")]" ;
        }
        #endif

        #ifndef OPT_OYZ
        // don't need to replace
        // {oyz}
        if ( (iter->tag[0] == false && iter->tag[1] == true && iter->tag[2] == true) ){
           code_out<<s.substr(iter->bgn, iter->end - iter->bgn + 1);
        }
        #else
        if ( (iter->tag[0] == false && iter->tag[1] == true && iter->tag[2] == true) ){
          code_out<< "ldm_ptr_" << iter->getID <<"[";
          code_out<< "j+(" << iter->off[0] <<")]" ;
        }
        #endif

    strBgn = iter->end + 1;  
  }
  code_out<<s.substr(strBgn, s.size()-strBgn);
  // std::cout<<code_out.str()<<std::endl;
  return;
}

//生成athread代码，根据flag分三种情况
void generateAthread(const char flag, const std::vector<listInfo> &R, const std::map<int, std::string> &dt, std::stringstream &code){
  //flag == 'o', athread before for k
  //flag == 'k', athread after for k
  //flag == 'j', athread after for j
 
  std::string space;
  switch (flag){
    case 'o': 
      space = "  ";
      break;
    case 'k': 
      space = "    ";
      break;
    case 'j': 
      space = "      ";
      break;
  }
  // para : jj, g_bgn, g_size, ldm_occupy
  std::vector<listInfo>::const_iterator iter;
  //sujul_add
  int prev = -1;
  code<< "\n// generateAthread --> " << flag << "\n\n";
    
  code<< space << "athread_cnt_" << flag << "=0; \n";

  for (iter = R.begin(); iter != R.end(); iter++){
    std::map<int, std::string>::const_iterator dt_iter = dt.find(iter->no);
    assert(dt_iter != dt.end());
    std::string tmpDt = dt_iter->second;
    switch (flag){
      case 'o':{
        // {xoo}
        if ( (iter->tag[0] == true && iter->tag[1] == false && iter->tag[2] == false) ){
          code<< space << "// TYPE xoo \n";
          code<< space << "// S = " << iter->no << ", S_id = " << iter->noS << " \n";
          //code<< space << "g_bgn = calc_id2(ist - o, o, o, " ;
          code<< space << "g_bgn = calc_id2(i_outer - o, o, o, " ;
          code<< "S" << iter->noS << "_0, " ;
          code<< "S" << iter->noS << "_1) ;\n" ;
          code<< space << "g_size = i_size + 2*o ;\n" ;
          code<< space << "CRTS_dma_get(ldm_ptr_" << iter->getID <<", list_" << iter->no  << "+g_bgn, " ;
          code<< ", sizeof(" << tmpDt << ")*(g_size)); \n";
          code<< space << "athread_cnt_" << flag << "++; \n\n";
          break;
        }
        #ifdef OPT_OYO
        // {oyo}
        if ( (iter->tag[0] == false && iter->tag[1] == true && iter->tag[2] == false) ){
          code<< space << "// TYPE oyo \n";
          code<< space << "// S = " << iter->no << ", S_id = " << iter->noS << " \n";
          code<< space << "for(jj = jst-o; jj < jed+o; jj++){ \n";
          code<< space << "ldm_ptr_" << iter->getID ;
          code<< "[jj] = list_" << iter->no << "[calc_id2(o , jj, o, " ;
          code<< "S" << iter->noS << "_0, " ;
          code<< "S" << iter->noS << "_1)] ;\n" ;
          code<< space << "}\n";
          break;
        }
        #endif

        #ifdef OPT_OOZ
        // {ooz}
        if ( (iter->tag[0] == false && iter->tag[1] == false && iter->tag[2] == true) ){
          code<< space << "// TYPE ooz \n";
          code<< space << "// S = " << iter->no << ", S_id = " << iter->noS << " \n";
          code<< space << "for(kk = kst-o; kk < ked+o; kk++){ \n";
          code<< space << "ldm_ptr_" << iter->getID ;
          code<< "[kk] = list_" << iter->no << "[calc_id2(o , o, kk, " ;
          code<< "S" << iter->noS << "_0, " ;
          code<< "S" << iter->noS << "_1)] ;\n" ;
          code<< space << "}\n";
          break;
        }
        #endif


        // deprecated, because that we have to optimize 32*32*50 input matrix
        #if 0
        //{xyo}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == false) ){
          code<< space << "// TYPE xyo \n";
          code<< space << "// S = " << iter->no << ", S_id = " << iter->noS << " \n";
          code<< space << "g_len = 0;\n" ;
          code<< space << "for(jj = jst+my_id; jj < jed; jj+=SLAVES){ \n";
          //code<< space << "g_bgn = calc_id2(ist - o, jj+(" << iter->off[1] << "), o, " ;
          code<< space << "g_bgn = calc_id2(i_outer - o, jj+(" << iter->off[1] << "), o, " ;
          code<< "S" << iter->noS << "_0, " ;
          code<< "S" << iter->noS << "_1) ;\n" ;
          code<< space << "g_size = i_size + 2*0 ;\n" ;
          code<< space << "CRTS_dma_get(PE_MODE, list_" << iter->no  << "+g_bgn, " ;
          code<< "ldm_ptr_" << iter->getID << "+g_len";
          code<< ", sizeof(" << tmpDt << ")*(g_size), &get_reply_" << flag << ", 0, 0, 0); \n";
          code<< space << "g_len += g_size;\n" ;
          code<< space << "athread_cnt_" << flag << "++; \n";
          code<< space << "} \n\n";
          break;
        }
        #endif

        #ifndef XYO_TO_XYZ
        //{xyo}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == false) ){
            code << space << "// TYPE xyo \n";
            code << space << "// S = " << iter->no << ", S_id = " << iter->noS << " \n";
            //simd ld/st optimize start
            if (prev == iter->no && iter->off[1])
            {
              if (iter->off[1] == 1)
              {
                code << space << "g_len = 0;\n";
              }
              else if (iter->off[1] == -1)
              {
                code << space << "g_len = g_size;\n";
              }
              code << space << "doublev8 vtemp" << iter->getID << ";\n";
              code << space << "for (jj = 0; jj < (xyo_y_end - xyo_y_bgn) * g_size; jj += 8){\n";
              if (iter->off[1] == 1)
              {
                code << space + "  "
                     << "simd_loadu(vtemp" << iter->getID << ", &ldm_ptr_" << (iter->getID - 1) << "[g_len + g_size + jj]);\n";
              }
              else if (iter->off[1] == -1)
              {
                code << space + "  "
                     << "simd_loadu(vtemp" << iter->getID << ", &ldm_ptr_" << (iter->getID - 1) << "[g_len - g_size + jj]);\n";
              }
              code << space + "  "
                   << "simd_storeu(vtemp" << iter->getID << ", &ldm_ptr_" << iter->getID << "[g_len + jj]);\n";
              code << space << "}\n";
              if (iter->off[1] == 1)
              {
                code << space << "jj = xyo_y_end;\n";
                code << space << "g_len = (xyo_y_end - xyo_y_bgn) * g_size;\n";
              }
              else if (iter->off[1] == -1)
              {
                code << space << "jj = xyo_y_bgn;\n";
                code << space << "g_len = 0;\n";
              }
              code << space << "if(jj <= xyo_y_end){\n";
              code << space << "g_bgn = calc_id2(i_outer - o, jj + (" << iter->off[1] << "), o, S" << iter->noS << "_0, S" << iter->noS << "_1);\n";
              code << space << "CRTS_dma_get(ldm_ptr_" << iter->getID << " + g_len, list_" << iter->no << " + g_bgn, sizeof(double) * (g_size));\n";
              code << space << "athread_cnt_o += xyo_y_end - xyo_y_bgn + 1;\n";
              code << space << "}\n";
            }//simd ld/st optimize end
            else
            {
              code << space << "g_len = 0;\n";
              code << space << "for(jj = xyo_y_bgn; jj <= xyo_y_end; jj++){ \n";
              code << space << "g_bgn = calc_id2(i_outer - o, jj+(" << iter->off[1] << "), o, ";
              code << "S" << iter->noS << "_0, ";
              code << "S" << iter->noS << "_1) ;\n";
              code << space << "g_size = i_size + 2*o ;\n";
              code << space << "CRTS_dma_get(";
              code << "ldm_ptr_" << iter->getID << "+g_len"
                   << ", list_" << iter->no << "+g_bgn";
              code << ", sizeof(" << tmpDt << ")*(g_size)); \n";
              code << space << "g_len += g_size;\n";
              code << space << "athread_cnt_" << flag << "++; \n";
              code << space << "} \n\n";
            }
          break;
        }
        #endif

        break;
      }
 
      case 'k':{
        #ifdef OPT_OYZ
        // {oyz}
        if ( (iter->tag[0] == false && iter->tag[1] == true && iter->tag[2] == true) ){
          code<< space << "// TYPE oyz \n";
          code<< space << "// S = " << iter->no << ", S_id = " << iter->noS << " \n";
          code<< space << "for(jj = jst-o; jj < jed+o; jj++){ \n";
          code<< "ldm_ptr_" << iter->getID ;
          code<< space << "[jj] = calc_id2(o , jj, k, " ;
          code<< "S" << iter->noS << "_0, " ;
          code<< "S" << iter->noS << "_1) ;\n" ;
          code<< space << "}\n";
          break;
        }
        #endif

        // NOTHING
        break;
      }
     
      case 'j':{
        #ifdef XYO_TO_XYZ
        // {xyo}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == false) ){
          code<< space << "// TYPE xyz \n";
          code<< space << "// S = " << iter->no << ", S_id = " << iter->noS << " \n";
          //code<< space << "g_bgn = calc_id2(ist - o, j+("<< iter->off[1] << "), k+(" << iter->off[2] << "), " ;
          code<< space << "g_bgn = calc_id2(i_outer - o, j+("<< iter->off[1] << "), o, " ;
          code<< "S" << iter->noS << "_0," ;
          code<< "S" << iter->noS << "_1) ;\n" ;
          code<< space << "g_size = i_size + 2*o ;\n" ;
          code<< space << "CRTS_dma_get(" ;
          code<< "ldm_ptr_" << iter->getID,", list_" << iter->no  << "+g_bgn";
          code<< ", sizeof(" << tmpDt << ")*(g_size)); \n";
          code<< space << "athread_cnt_" << flag << "++; \n\n";
          break;
        }
        #endif

        //{xoz}
        if ( (iter->tag[0] == true && iter->tag[1] == false && iter->tag[2] == true) ){
          code<< space << "// TYPE xoz \n";
          code<< space << "// S = " << iter->no << ", S_id = " << iter->noS << " \n";
          //code<< space << "g_bgn = calc_id2(ist - o, o, k+(" << iter->off[2] << "), " ;
          code<< space << "g_bgn = calc_id2(i_outer - o, o, k+(" << iter->off[2] << "), " ;
          code<< "S" << iter->noS << "_0, " ;
          code<< "S" << iter->noS << "_1) ;\n" ;
          code<< space << "g_size = i_size + 2*o ;\n" ;
          code<< space << "CRTS_dma_get(" ;
          code<< "ldm_ptr_" << iter->getID<<", list_" << iter->no  << "+g_bgn, ";
          code<< ", sizeof(" << tmpDt << ")*(g_size)); \n";
          code<< space << "athread_cnt_" << flag << "++; \n\n";
          break;
        }
        // {xyz}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == true) ){
          code<< space << "// TYPE xyz \n";
          code<< space << "// S = " << iter->no << ", S_id = " << iter->noS << " \n";
          //code<< space << "g_bgn = calc_id2(ist - o, j+("<< iter->off[1] << "), k+(" << iter->off[2] << "), " ;
          code<< space << "g_bgn = calc_id2(i_outer - o, j+("<< iter->off[1] << "), k+(" << iter->off[2] << "), " ;
          code<< "S" << iter->noS << "_0," ;
          code<< "S" << iter->noS << "_1) ;\n" ;
          code<< space << "g_size = i_size + 2*o ;\n" ;
          code<< space << "CRTS_dma_get(" ;
          code<< "ldm_ptr_" << iter->getID <<", list_" << iter->no  << "+g_bgn" ;
          code<< ", sizeof(" << tmpDt << ")*(g_size)); \n";
          code<< space << "athread_cnt_" << flag << "++; \n\n";
          break;
        }
        break;
      }
      
    }
    //sujul_add
    prev = iter->no;
  }

  code<< "\n// Finish generateAthread --> " << flag << "\n\n";

}

// 生成前期的变量声明信息
// void generateDeclare(const std::vector<listInfo> &R, const std::map<int, std::string> &dt, std::stringstream &code){
// void generateDeclare(const std::vector<listInfo> &R, const std::map<int, std::string> &dt, std::stringstream &code, bool hasZ)
void generateDeclare(const std::vector<listInfo> &R, const std::map<int, std::string> &dt, std::stringstream &code, bool hasZ, bool exist_math_operator, int tmp_id)
{
  std::vector<listInfo>::const_iterator iter;
  char okj[] = "ojk";
  code << "\n// generateDeclare\n";
  for (int i = 0; i < 3; i++)
  {
    code << "  int athread_cnt_" << okj[i] << "=0; \n";
  }
  code << "  int g_len = 0;\n";

  // SQX EDITED BEGIN
  if (hasZ)
  {
    // code<<"   int SLAVES = SLAVES_XYZ;\n";
  }
  else
  {
    // code<<"   int SLAVES = SLAVES_XYO;\n";
  }
  // code<<"   if(sp[0] < 64 && sp[1] < 64 && sp[2] == o){ SLAVES = SLAVES_XYO; } \n";
  // SQX EDITIED END
  code << "\n//  Code to fuse for(j) and for(k)\n";
  code << "  const int cnt_jk_size = (jed-jst)*(ked-kst); \n";
  code << "  const int slave_size = ((jed-jst)*(ked-kst)-1)/SLAVES + 1 ;\n";
  code << "  const int slave_left = ((jed-jst)*(ked-kst)-1)\%SLAVES + 1 ;\n";
  code << "  int slave_bgn, slave_end; \n";
  code << "  if(my_id < slave_left){slave_bgn = my_id*slave_size; slave_end = (my_id+1)*slave_size;} \n";
  code << "  else{slave_bgn = (my_id-slave_left)*(slave_size-1)+slave_left*slave_size; slave_end = (my_id-slave_left+1)*(slave_size-1)+slave_left*slave_size;} \n";
  code << "  const int xyo_y_bgn = slave_bgn/(ked-kst) + jst; \n";
  code << "  const int xyo_y_end = (slave_end-1)/(ked-kst) + jst; \n";
  code << "//  Finish Code to fuse for(j) and for(k)\n";

  // para : jj, g_bgn, g_size, ldm_occupy
  code << "  volatile int jj, kk, g_bgn, g_size; \n";
  code << "  int result_g_bgn, result_g_size; \n";
  code << "  int cnt_jk; \n";
  code << "  unsigned long ldm_occupy = 0; \n";

  code<< "  int i_inner, i_outer, i_size;\n";
  //sujul_add
  //DMA_SIZE optimize start
  int memory_total = 131072 - 64 - R.size() * 64;
  std::stringstream memory_sub;
  memory_sub.str("");
  memory_sub << "(0";
  std::stringstream size_coefficient;
  size_coefficient.str("");
  size_coefficient << "(sizeof(double)";
  for (iter = R.begin(); iter != R.end(); iter++)
  {
    std::map<int, std::string>::const_iterator dt_iter = dt.find(iter->no);
    assert(dt_iter != dt.end());
    std::string tmpDt = dt_iter->second;

    // {xoo}
    if ((iter->tag[0] == true && iter->tag[1] == false && iter->tag[2] == false))
    {
      memory_sub << "+sizeof(" << tmpDt << ")*2*o";
      size_coefficient << "+sizeof(" << tmpDt << ")";
      continue;
    }

#ifdef OPT_OOZ
    // {ooz}
    if ((iter->tag[0] == false && iter->tag[1] == false && iter->tag[2] == true))
    {
      memory_sub << "+sizeof(" << tmpDt << ")*(ked-kst + 2*o)";
      continue;
    }
#endif

#ifndef XYO_TO_XYZ
    // {xyo}
    if ((iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == false))
    {
      memory_sub << "+sizeof(" << tmpDt << ")*2*o*(xyo_y_end-xyo_y_bgn+1)";
      size_coefficient << "+sizeof(" << tmpDt << ")*(xyo_y_end-xyo_y_bgn+1)";
      continue;
    }
#endif

    //{xoz}
    if ((iter->tag[0] == true && iter->tag[1] == false && iter->tag[2] == true))
    {
      memory_sub << "+sizeof(" << tmpDt << ")*2*o";
      size_coefficient << "+sizeof(" << tmpDt << ")";
      continue;
    }
    // {xyz}
    if ((iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == true))
    {
      memory_sub << "+sizeof(" << tmpDt << ")*2*o";
      size_coefficient << "+sizeof(" << tmpDt << ")";
      continue;
    }
  }
  memory_sub << ")";
  size_coefficient << ")";
  code << "  volatile int COMPUTE_SIZE = (" << memory_total << "-" << memory_sub.str() << ")/" << size_coefficient.str() << ";\n";
  code << "  volatile int DMA_SIZE = 64;\n";
  code << "  while(DMA_SIZE * 2 <= COMPUTE_SIZE){DMA_SIZE *= 2;}\n";
  //DMA_SIZE optimize end
  // important variables
  code<< "  volatile const int SEG_SIZE = DMA_SIZE;\n";
  code<< "  //char MEM[128*1024];\n";

  code<< "  double* ldm_ptr_result__ = ALIGNED(MEM); \n";
  code<< "ldm_occupy = (unsigned long)ldm_ptr_result__ - (unsigned long)MEM + sizeof(double) * (SEG_SIZE); \n";
//******************* ECNU EDITED BEGIN *******************//
  if (exist_math_operator) {
    // code << "  double* ldm_ptr_tmp__ = ALIGNED(MEM + ldm_occupy); \n";
    // code << "  ldm_occupy = (unsigned long)ldm_ptr_tmp__ - (unsigned long)MEM + sizeof(double) * (SEG_SIZE); \n";
    code << "  double* ldm_ptr_tmp__= (double*)ldm_malloc(sizeof(double) * (SEG_SIZE)); \n";
    for (int i = 0; i <= tmp_id; ++i) {
      // code << "  double* ldm_ptr_tmp_" << i << "__ = ALIGNED(MEM + ldm_occupy); \n";
      // code << "  ldm_occupy = (unsigned long)ldm_ptr_tmp_" << i << "__ - (unsigned long)MEM + sizeof(double) * (SEG_SIZE); \n";
      code << "  double* ldm_ptr_tmp_" << i << "__ = (double*)ldm_malloc(sizeof(double) * (SEG_SIZE)); \n";

    }
  }
  //******************* ECNU EDITED END *******************//
  for (iter = R.begin(); iter != R.end(); iter++){
    std::map<int, std::string>::const_iterator dt_iter = dt.find(iter->no);
    assert(dt_iter != dt.end());
    std::string tmpDt = dt_iter->second;
    std::stringstream tmpRep;

        // {xoo}
        if ( (iter->tag[0] == true && iter->tag[1] == false && iter->tag[2] == false) ){
          tmpRep.str("");
          tmpRep<< "sizeof(" << tmpDt << ") * ";
          tmpRep<< "(SEG_SIZE + 2*o)" ;
          code<< "  "<< tmpDt << "* ldm_ptr_" << iter->getID ;
          code<< " = ALIGNED(MEM + ldm_occupy); \n";
          code<< "ldm_occupy = " << "(unsigned long)" << "ldm_ptr_" << iter->getID << " - (unsigned long)MEM" << " + " << tmpRep.str() << "; \n" ;
          continue;
        }
        #ifdef OPT_OYO
        // {oyo}
        if ( (iter->tag[0] == false && iter->tag[1] == true && iter->tag[2] == false) ){
          tmpRep.str("");
          tmpRep<< "sizeof(" << tmpDt << ") * ";
          tmpRep<< "(jed-jst + 2*o)" ;
          code<< "  "<< tmpDt << "* ldm_ptr_" << iter->getID ;
          code<< " = ALIGNED(MEM + ldm_occupy); \n";
          code<< "ldm_occupy = " << "(unsigned long)" << "ldm_ptr_" << iter->getID << " - (unsigned long)MEM" << " + " << tmpRep.str() << "; \n" ;
          continue;
        }
        #endif

        #ifdef OPT_OOZ
        // {ooz}
        if ( (iter->tag[0] == false && iter->tag[1] == false && iter->tag[2] == true) ){
          tmpRep.str("");
          tmpRep<< "sizeof(" << tmpDt << ") * ";
          tmpRep<< "(ked-kst + 2*o)" ;
          code<< "  "<< tmpDt << "* ldm_ptr_" << iter->getID ;
          code<< " = ALIGNED(MEM + ldm_occupy); \n";
          code<< "ldm_occupy = " << "(unsigned long)" << "ldm_ptr_" << iter->getID << " - (unsigned long)MEM" << " + " << tmpRep.str() << "; \n" ;
          continue;
        }
        #endif

        #ifdef OPT_OYZ
        // {oyz}
        if ( (iter->tag[0] == false && iter->tag[1] == true && iter->tag[2] == true) ){
          tmpRep.str("");
          tmpRep<< "sizeof(" << tmpDt << ") * ";
          tmpRep<< "(jed-jst + 2*o)" ;
          code<< "  "<< tmpDt << "* ldm_ptr_" << iter->getID ;
          code<< " = ALIGNED(MEM + ldm_occupy); \n";
          code<< "ldm_occupy = " << "(unsigned long)" << "ldm_ptr_" << iter->getID << " - (unsigned long)MEM" << " + " << tmpRep.str() << "; \n" ;
          continue;
        }
        #endif


        // scrapted
        // {ooz}
        //if ( (iter->tag[0] == false && iter->tag[1] == false && iter->tag[2] == true) ){
        //  code<< "(ked - kst + 2*o)) ; \n" ;
        //  continue;
        //}

        // deprecated, because that we have to optimize 32*32*50 input matrix
        #if 0
        // {xyo}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == false) ){
          tmpRep.str("");
          tmpRep<< "sizeof(" << tmpDt << ") * ";
          //tmpRep<< "(ied-ist+2*o)*((jed-jst-1)/SLAVES+1)" ;
          tmpRep<< "(SEG_SIZE+2*o)*((jed-jst-1)/SLAVES+1)" ;
          code<< "  "<< tmpDt << "* ldm_ptr_" << iter->getID ;
          code<< " = ALIGNED(MEM + ldm_occupy); \n";
          code<< "ldm_occupy = " << "(unsigned long)" << "ldm_ptr_" << iter->getID << " - (unsigned long)MEM" << " + " << tmpRep.str() << "; \n" ;
          continue;
        }
        #endif
        #ifndef XYO_TO_XYZ
        // {xyo}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == false) ){
          tmpRep.str("");
          tmpRep<< "sizeof(" << tmpDt << ") * ";
          tmpRep<< "(SEG_SIZE+2*o)*(xyo_y_end-xyo_y_bgn+1)" ;
          code<< "  "<< tmpDt << "* ldm_ptr_" << iter->getID ;
          code<< " = ALIGNED(MEM + ldm_occupy); \n";
          code<< "ldm_occupy = " << "(unsigned long)" << "ldm_ptr_" << iter->getID << " - (unsigned long)MEM" << " + " << tmpRep.str() << "; \n" ;
          continue;
        }
        #else
        // {xyo}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == false) ){
          tmpRep.str("");
          tmpRep<< "sizeof(" << tmpDt << ") * ";
          tmpRep<< "(SEG_SIZE + 2*o)" ;
          code<< "  "<< tmpDt << "* ldm_ptr_" << iter->getID ;
          code<< " = ALIGNED(MEM + ldm_occupy); \n";
          code<< "ldm_occupy = " << "(unsigned long)" << "ldm_ptr_" << iter->getID << " - (unsigned long)MEM" << " + " << tmpRep.str() << "; \n" ;
          continue;
        }
        #endif

        //{xoz}
        if ( (iter->tag[0] == true && iter->tag[1] == false && iter->tag[2] == true) ){
          tmpRep.str("");
          tmpRep<< "sizeof(" << tmpDt << ") * ";
          tmpRep<< "(SEG_SIZE + 2*o)" ;
          code<< "  "<< tmpDt << "* ldm_ptr_" << iter->getID ;
          code<< " = ALIGNED(MEM + ldm_occupy); \n";
          code<< "ldm_occupy = " << "(unsigned long)" << "ldm_ptr_" << iter->getID << " - (unsigned long)MEM" << " + " << tmpRep.str() << "; \n" ;
          continue;
        }
        // {xyz}
        if ( (iter->tag[0] == true && iter->tag[1] == true && iter->tag[2] == true) ){
          tmpRep.str("");
          tmpRep<< "sizeof(" << tmpDt << ") * ";
          tmpRep<< "(SEG_SIZE + 2*o)" ;
          code<< "  "<< tmpDt << "* ldm_ptr_" << iter->getID ;
          code<< " = ALIGNED(MEM + ldm_occupy); \n";
          code<< "ldm_occupy = " << "(unsigned long)" << "ldm_ptr_" << iter->getID << " - (unsigned long)MEM" << " + " << tmpRep.str() << "; \n" ;
          continue;
        }
  }

  code<< "\n// Test ldm occupy\n";
  code<< "if(ldm_occupy > 128*1024){";
  code<< "if(my_id == 0) printf(\"LDM_ERROR!!!, ldm_occupy = %d\\n\", ldm_occupy); printf(\"%sLine %d:\", __FILE__, __LINE__);abort();} \n";
  code<< "// Test ldm occupy. FINISH \n";
  code<< "\n// Finish generateDeclare\n";

}


// 生成free
void generateFree(const std::vector<listInfo> &R, std::stringstream &code,bool exist_math_operator,int tmp_id){
#if 0 
{
  std::vector<listInfo>::const_iterator iter;
  code<< "\n// generateFree\n";

  for (iter = R.begin(); iter != R.end(); iter++){
        if ( (iter->tag[0] == false && iter->tag[1] == true && iter->tag[2] == false) ||
             (iter->tag[0] == false && iter->tag[1] == true && iter->tag[2] == true) ){
          continue;
        }

        if ( (iter->tag[0] == false && iter->tag[1] == false && iter->tag[2] == true) ){
          continue;
        }
    code<< "  ldm_free(ldm_ptr_" << iter->getID << ") ;\n";
  }
    code<< "  ldm_free(ldm_ptr_result) ;\n";
  code<< "\n// Finish generateFree\n";
}
#endif
  if (exist_math_operator) {
    // code << "  double* ldm_ptr_tmp__ = ALIGNED(MEM + ldm_occupy); \n";
    // code << "  ldm_occupy = (unsigned long)ldm_ptr_tmp__ - (unsigned long)MEM + sizeof(double) * (SEG_SIZE); \n";
    code << "  ldm_free(ldm_ptr_tmp__,sizeof(double) * (SEG_SIZE)); \n";
    for (int i = 0; i <= tmp_id; ++i) {
      // code << "  double* ldm_ptr_tmp_" << i << "__ = ALIGNED(MEM + ldm_occupy); \n";
      // code << "  ldm_occupy = (unsigned long)ldm_ptr_tmp_" << i << "__ - (unsigned long)MEM + sizeof(double) * (SEG_SIZE); \n";
      code << "  ldm_free(ldm_ptr_tmp_" << i << "__,sizeof(double) * (SEG_SIZE)); \n";

    }
  }
}

bool getIsFromString(const std::stringstream &ss1) {
    bool hasZ = 1;
    std::string hasOOZ("A001");
    std::string hasOYZ("A011");
    std::string hasXOZ("A101");
    std::string hasXYZ("A111");
    std::string s(ss1.str());
    string::size_type idx;

    idx = s.find(hasOOZ);
    if(idx != string::npos) { return hasZ; }
    idx = s.find(hasOYZ);
    if(idx != string::npos) { return hasZ; }
    idx = s.find(hasXOZ);
    if(idx != string::npos) { return hasZ; }
    idx = s.find(hasXYZ);
    if(idx != string::npos) { return hasZ; }
    hasZ = 0;
    return hasZ;
}
//#ifdef XYO_TO_XYZ
//    #undef XYO_TO_XYZ
//#endif
//#ifdef OPT_OYO
//    #undef OPT_OYO
//#endif
//#ifdef OPT_OOZ
//    #undef OPT_OOZ
//#endif
//#ifdef OPT_OYZ
//    #undef OPT_OYZ
//#endif

//******************* MINGZHEN EDITIED END *******************//


    
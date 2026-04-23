#include "Jit_Driver.hpp"

int Jit_Driver::insert_gcc(size_t hash, const stringstream &code, const stringstream &sw_code, const stringstream &host_code, const stringstream &slave_code)
{
  //******************* SQX EDITIED END *******************//
  int myrank;
  // std::cout<<"gcc"<<std::endl;
  FusionKernelPtr fk_ptr = get(hash);
  if (fk_ptr != NULL)
    return -1;
  stringstream pathname;
  // char current_absolute_path[PATH_MAX];
  // int cnt = readlink("/proc/self/exe", current_absolute_path, PATH_MAX);
  // if (cnt < 0 || cnt >= PATH_MAX)
  //{
  //   printf("***Error***\n");
  // }
  // current_absolute_path[cnt]='\0';
  // int i;
  // for (i = cnt-1; i >=0; --i)
  //{
  //   if (current_absolute_path[i] == '/')
  //   {
  //     current_absolute_path[i+1] = '\0';
  //     break;
  //   }
  // }
  // pathname<<current_absolute_path;
  pathname << "/home/export/online1/mdt00/shisuan/swliuyao/oa/hzy/openarray-ecnu/";
  MPI_Comm_rank(MPI_COMM_WORLD, &myrank);
  pathname << "kernel_folder.slave"; //<<myrank;
  // cout<<pathname.str()<<endl;
  //       if(myrank == 0)
  //         if(access(pathname.str().c_str(),0)==-1)
  //         {
  //           if (mkdir(pathname.str().c_str(),0777))
  //           {
  //             printf("creat folder failed:");
  //             printf(pathname.str().c_str());
  //           }
  //         }
  stringstream filename, sw_filename, host_filename, slave_filename;
  filename << pathname.str() << "/kernel_master_" << hash << ".cpp";
  sw_filename << pathname.str() << "/slave/kernel_" << hash << ".cpp";
  host_filename << pathname.str() << "/slave/kernel_host_" << hash << ".c";
  slave_filename << pathname.str() << "/slave/kernel_slave_" << hash << ".c";

  stringstream objname;
  objname << pathname.str() << "/kernel_master_" << hash << ".so";
  ofstream sourcefile;
  stringstream cmd;
  // cmd<<"gcc -shared -fPIC -nostartfiles -O0 -finline -inline-level=2 -finline-functions -no-inline-factor -g -w -o "<<objname.str().c_str()<<" "<<filename.str().c_str();
  // cmd<<"gcc -shared -fPIC -nostartfiles -xHost -O3 -Ofast -finline -inline-level=2 -finline-functions -no-inline-factor -g -w -o "<<objname.str().c_str()<<" "<<filename.str().c_str();
  cmd << "swgcc -shared -fPIC -O3 -mieee -g -w -lm -o " << objname.str().c_str() << " " << filename.str().c_str() << "\n";
  // cout<<cmd.str()<<endl;
  // cmd<<"pwd";
  // cout<<objname.str().c_str()<<endl;

  if (myrank == 0)
  {

    bool needcompile = true;
    // needcompile = false;
    if (needcompile)
      if (access(filename.str().c_str(), F_OK) == 0)
      {
        ifstream oldfile;
        oldfile.open(filename.str());
        stringstream oldbuffer;
        oldbuffer << oldfile.rdbuf();
        if (oldbuffer.str() == code.str() && access(objname.str().c_str(), F_OK) == 0)
        {
          needcompile = false;
          // cout<<"do not need to compile"<<endl;
        }
      }
    if (true) // needcompile)
    {
      // if(access(filename.str().c_str(), F_OK) == -1)
      {
        sourcefile.open(filename.str());
        sourcefile << code.str();
        sourcefile.close();

        sourcefile.open(sw_filename.str());
        sourcefile << sw_code.str();
        sourcefile.close();

        sourcefile.open(host_filename.str());
        sourcefile << host_code.str();
        sourcefile.close();

        sourcefile.open(slave_filename.str());
        sourcefile << slave_code.str();
        sourcefile.close();

        ofstream shfile;
        shfile.open("/home/export/online1/mdt00/shisuan/swliuyao/oa/hzy/openarray-ecnu/kernel_folder.slave/1.sh");
        shfile << cmd.str();
        shfile.close();
      }
      while (1 == 1)
      {
        if (access(objname.str().c_str(), F_OK) == 0)
        {
          // cout<<": \n"<<objname.str()<<endl;
          // cout<<"done"<<endl;
          break;
        }
        else
        {
          cout << "wait compile" << endl;
          sleep(1);
        }
      }
    }
  }
  MPI_Barrier(MPI_COMM_WORLD);
  uint64_t Entry;
  void *dlHandle = NULL;

  stringstream funcname;
  funcname << "kernel_" << hash;
  dlHandle = dlopen(objname.str().c_str(), RTLD_LAZY);
  int dltime = 0;
  while (dlHandle == NULL)
  {
    sleep(1);
    dltime++;
    dlHandle = dlopen(objname.str().c_str(), RTLD_LAZY);
    std::cout << "dlopen again " << dltime << std::endl;
  }
  char *error = NULL;
  Entry = (uint64_t)dlsym(dlHandle, funcname.str().c_str());
  if ((error = dlerror()) != NULL)
  {
    printf("dlsym error(%s).\n", error);
    return -1;
  }

  fk_ptr = (kernel_func)Entry;
  kernel_dict[hash] = fk_ptr;

  return 1;
}

FusionKernelPtr Jit_Driver::get(size_t hash)
{
  if (kernel_dict.find(hash) == kernel_dict.end())
    return NULL;
  return kernel_dict[hash];
}

void Jit_Driver::testgcc()
{
  if (system("swgcc -v 2> /dev/null") == 0)
  {
    havegcc = 1;
    // std::cout<<"use gcc."<<std::endl;
  }
  else
  {
    havegcc = 0;
    // std::cout<<"use llvm."<<std::endl;
  }
}

void Jit_Driver::insert(size_t hash, const stringstream &code, const stringstream &sw_code, const stringstream &host_code, const stringstream &slave_code)
{
  //      if(havegcc == -1)
  //        testgcc();
  //      cout<<"compile:"<<hash<<endl;
  if (1 == 1)
  {
    if (insert_gcc(hash, code, sw_code, host_code, slave_code) == 1)
      return;
  }
  return;
}

static Jit_Driver *global()
{
  static Jit_Driver jit;
  return &jit;
}

name = main
compile_thread = -j8

#if you put the exteranl libaray in one directory

#if you put the external library seperately in different directories.
#use the following configureaton

EXT_LIB_LINK = -L/usr/sw/yyzlib/pnetcdf/lib -lpnetcdf -ldl -Wl,-rpath=${JIT_LIB}

oplevel0 = -O0 -w -g  -std=c++0x -D_WITHOUT_LLVM_ -DSUNWAY -I/home/export/online1/mdt00/shisuan/swliuyao/oa/lib/armadillo -I/usr/sw/yyzlib/pnetcdf/include -fpermissive -faddress_align=64 
oplevel3 = -O3 -w  -std=c++0x -D_WITHOUT_LLVM_ -DSUNWAY    -I/home/export/online1/mdt00/shisuan/swliuyao/oa/lib/armadillo -I/usr/sw/yyzlib/pnetcdf/include -fpermissive -faddress_align=64

FC = mpif90  ${oplevel3} -mieee
CC = mpicc  ${oplevel3} -mieee -msimd
SWCC = swgcc ${oplevel3} -mieee
CXX = mpicxx ${oplevel3} -mieee -msimd

FCFLAGS  =

CXXFLAGS =

CFLAGS   =

LIBS = ${EXT_LIB} ${EXT_LIB_LINK} -lstdc++

######## MINGZHEN added #########
#
OBJS_SW =	$(addsuffix .o, $(basename $(wildcard fusion-kernels/*.c)))
FUSION_DIR = $(wildcard fusion-kernels)
#
######## MINGZHEN added #########

OBJS = $(addsuffix .o,  $(basename $(wildcard *.cpp))) 	\
	$(addsuffix .d,  $(basename $(wildcard *.cpp))) 	\
	$(addsuffix .o, $(basename $(wildcard utils/*.cpp))) 	\
	$(addsuffix .o, $(basename $(wildcard c-interface/*.cpp))) \
	$(addsuffix .o, $(basename $(wildcard modules/*/*.cpp))) \
	$(addsuffix .o, $(basename $(wildcard fusion-kernels/*.cpp))) \
	$(addsuffix .o, $(basename $(wildcard fusion-kernels/*.c))) \
	modules/basic/kernel_sw_slave.o \
	modules/mat_mult/ecnu_slave.o 	#ECNU addition 
# $(addsuffix .o, $(basename $(wildcard scalapack/*.c)))

OBJ_FORTRAN_LIB = ${OBJS} \
	$(addsuffix .o, $(basename $(wildcard fortran/*.F90)))

OBJ_FORTRAN = ${OBJ_FORTRAN_LIB} test/oa_test.o test/oa_main.o 

OBJ_MANUAL = user-manual/oa_main.o

OBJ_MAIN  = ${OBJS} $(addprefix ./test/, main.o)

OBJ_TEST = ${OBJS} $(addprefix ./unittest/, test_array.o gtest_main.o)

OBJ_TEST_PERF = ${OBJS} $(addprefix ./unittest/, test_perf.o)

.DEFAULT_GOAL := oalib_obj

MAKEFILE = makefile.sw

AA = $(wildcard *.cpp) $(wildcard modules/*/*.cpp)

debug:
	@echo ${OBJS}   

######## MINGZHEN added #########
#
sub_test:${OBJS_SW}
#	@echo ${OBJS_SW}   
#	@echo ${FUSION_DIR}   

${OBJS_SW}:
#	@echo test
	make -C ${FUSION_DIR}
#
######## MINGZHEN added #########

%.o: %.cpp
	$(CXX) ${EXT_INCLUDE} -c $(CXXFLAGS) $< -o $@

%.o: %.c
	$(CC) ${EXT_INCLUDE} -c $(CFLAGS) $< -o $@

%.o: %.F90
	$(FC) ${EXT_INCLUDE} -c ${FCFLAGS} $< -o $@

%.o: %.mod

%.d: %.cpp
	$(CXX) ${EXT_INCLUDE} -c $(CXXFLAGS) $< -o $*.o -MMD

#%.d: %.c
#	$(CXX) ${EXT_INCLUDE} -c $(CFLAGS) $< -o $*.o -MMD

#%.d: %.F90 
#	$(FC) ${FCFLAGS} -c $< -o $*.o -gen-dep=$*.d



# -include $(OBJ_FORTRAN:.o=.d) 
#-include $(OBJ_MAIN:.o=.d) 
#-include $(OBJ_TEST:.o=.d) 
#-include $(OBJ_TEST_PERF:.o=.d) 


all:
	@rm -rf main
	@echo "Cleaning..."
	@mkdir -p build 
	@./pre.sh
	@cd build && make clean  -f ${MAKEFILE}
	@echo "Cleaning done."
	@cd build && sed -i "s///g" ${MAKEFILE} && make main ${compile_thread} -f ${MAKEFILE} 
	cp build/main ./

quick:
	@rm -rf ${name}
	@echo "Cleaning..."
	@mkdir -p build 2>/dev/null
	@./test.sh
	@cd build
	@echo "Cleaning done."
	@cd build && sed -i "s///g" ${MAKEFILE} && make ${name} ${compile_thread} -f ${MAKEFILE}
	@cp build/${name} ./
	@mpirun -oversubscribe -n 8 ./${name} 6 6 6

main: ${OBJ_MAIN}  
	-${CXX} -rdynamic -o main ${OBJ_MAIN} ${LIBS}

testall:
	@rm -rf main
	@echo "Cleaning..."
	@mkdir -p build 2>/dev/null
	@./pre.sh
	@cd build && make clean  -f ${MAKEFILE}
	@echo "Cleaning done."
	@cd build && sed -i "s///g" ${MAKEFILE} && make testall_main ${compile_thread} -f ${MAKEFILE}
	@cp build/testall_main ./
	@mpirun -np 2 ./testall_main 

testall_main : ${OBJ_TEST}
	-${FC} -o testall_main ${OBJ_TEST} ${LIBS} 

testfortran:
	@rm -rf fortran_main
	@echo "Cleaning..."
	@mkdir -p build 2>/dev/null
	@./pre.sh
	@cd build && make clean  -f ${MAKEFILE}
	@echo "Cleaning done."
	@cd build &&sed -i "s///g" ${MAKEFILE} && make fortran_main ${compile_thread} -f ${MAKEFILE} 
	@cp build/fortran_main ./
	@mpirun -n 4 ./fortran_main

fortran_main : ${OBJ_FORTRAN}
	-${FC} -o fortran_main ${OBJ_FORTRAN} \
	${EXT_LIB_LINK} ${LIBS} -lgfortran

manual_main : ${OBJ_MANUAL}
	@rm -f manual_main
	-${FC} -mhybrid -o manual_main ${OBJ_MANUAL} \
	-L. -lopenarray -lm -lcxl_9cg -lm_slave -lswscalapack -lswlapack -lswblas -lgfortran ${LIBS}

# ${EXT_LIB_LINK} ${LIBS} -lgfortran -L. -lopenarray -lm -lm_slave -lswscalapack -ldl -lstdc++ -L/usr/sw/yyzlib/pnetcdf/lib -lpnetcdf \
# -lopenarray -lswscalapack -lswlapack -lswblas -lgfortran -lstdc++


oalib:
	@rm -rf fortran_main
	@echo "Cleaning..."
	@mkdir -p build 2>/dev/null
	@./pre.sh
	@cd build && make clean  -f ${MAKEFILE}
	@echo "Cleaning done."
	@cd build &&sed -i "s///g" ${MAKEFILE} && make oalib_obj ${compile_thread} -f ${MAKEFILE} 
	@cp build/libopenarray.a ./

oalib_obj: ${OBJ_FORTRAN_LIB}
	@rm -rf libopenarray.a
	@echo ${OBJ_FORTRAN_LIB}
	@ar rcs libopenarray.a ${OBJ_FORTRAN_LIB}


small:
	@make all -f ${MAKEFILE}
	@mpirun -n 4 ./main 4 3 2


# hzy
.PHONY:watch
watch:
	watch sh ../kernel_folder.slave/1.sh >/dev/null 2>/dev/null & echo $! > ../watch.pid

.PHONY:run
run:
	bsub -b -I -q q_sw_expr -share_size 10240 -host_stack 4096 -n $(NCGS) -cgsp 64 -exclu -J xxx_job ./manual_main $(NI) $(NJ) $(NK) $(NE)

hzy_test:
	@echo "Hello"
	@echo "Command line arguments: $(filter-out $@,$(MAKECMDGOALS))"

# end hzy


.PHONY:clean

clean:
	@find . -name "*.o" \
	-or -name "*.d*" \
	-or -name "main" \
	-or -name "fortran_main" \
	-or -name "testall_main" | \
	xargs rm -f  &>/dev/null
# -or -name "*.mod" \ ECNU

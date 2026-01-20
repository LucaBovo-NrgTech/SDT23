cmake_minimum_required(VERSION 3.15)

project(SDT23 LANGUAGES C CXX ASM)

find_bsp(
	ID com.sysprogs.project_importers.stm32.cubemx
	SOURCE_PROJECT SDT23.ioc
	HWREGISTER_LIST_FILE STM32G070.mcudef)

bsp_include_directories(Inc)
add_bsp_based_executable(
	NAME SDT23
	GENERATE_BIN
	GENERATE_MAP
	SOURCES
		${BSP_ROOT}/Src/AccMeas_func.c
		${BSP_ROOT}/Src/app_execute.c
		${BSP_ROOT}/Src/Aux_functions.c
		${BSP_ROOT}/Src/crc.c
		${BSP_ROOT}/Src/DComp_func.c
		${BSP_ROOT}/Src/Dig_IO.c
		${BSP_ROOT}/Src/ExternVar.c
		${BSP_ROOT}/Src/FFT.c
		${BSP_ROOT}/Src/FFTLib.c
		${BSP_ROOT}/Src/I2c_memory.c
		${BSP_ROOT}/Src/InitProcedure_func.c
		${BSP_ROOT}/Src/LIS3DH.c
		${BSP_ROOT}/Src/Logging.c
		${BSP_ROOT}/Src/PWM_uscita.c
		${BSP_ROOT}/Src/Scheduler.c
		${BSP_ROOT}/Src/SoftTimer.c
		${BSP_ROOT}/Src/STNH3MComControl_func.c
		${BSP_ROOT}/Src/uart.c
		${BSP_ROOT}/Src/UtilityFunctions.c
		${BSP_ROOT}/Inc/AccMeas_func.h
		${BSP_ROOT}/Inc/app_execute.h
		${BSP_ROOT}/Inc/Aux_functions.h
		${BSP_ROOT}/Inc/crc.h
		${BSP_ROOT}/Inc/DComp_func.h
		${BSP_ROOT}/Inc/Dig_IO.h
		${BSP_ROOT}/Inc/FFT.h
		${BSP_ROOT}/Inc/FFT_Constant.h
		${BSP_ROOT}/Inc/FFTLib.h
		${BSP_ROOT}/Inc/I2c_memory.h
		${BSP_ROOT}/Inc/LIS3DH.h
		${BSP_ROOT}/Inc/Logging.h
		${BSP_ROOT}/Inc/Memory_Map.h
		${BSP_ROOT}/Inc/PWM_uscita.h
		${BSP_ROOT}/Inc/Scheduler.h
		${BSP_ROOT}/Inc/SoftTimer.h
		${BSP_ROOT}/Inc/uart.h
		${BSP_ROOT}/Inc/UtilityFunctions.h
		${BSP_ROOT}/Inc/Init_procedure.h
		${BSP_ROOT}/Inc/main.h
	LINKER_SCRIPT STM32G030C8_flash.lds)

target_compile_options(SDT23 PRIVATE -Og)
target_include_directories(SDT23 PRIVATE Inc)
set_source_files_properties(${BSP_ROOT}/Core/Inc/main.h ${BSP_ROOT}/Src/Flash.c ${BSP_ROOT}/Inc/Flash.h PROPERTIES HEADER_FILE_ONLY TRUE)

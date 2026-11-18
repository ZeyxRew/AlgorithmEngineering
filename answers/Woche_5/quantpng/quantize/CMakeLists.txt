cmake_minimum_required(VERSION 3.9 FATAL_ERROR)
project(quantize LANGUAGES C)


add_library(quantize STATIC include/blur.h src/blur.c include/kmeans.h src/kmeans.c include/libimagequant.h src/libimagequant.c include/mediancut.h src/mediancut.c include/mempool.h src/mempool.c include/nearest.h src/nearest.c include/pam.h src/pam.c)

target_include_directories(quantize PUBLIC include)


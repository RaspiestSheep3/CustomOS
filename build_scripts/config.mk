#General - my machine stuff
export CFLAGS = -std=gnu99 -g
export CC = gcc
export CXX = g++
export LD = gcc
export ASM = nasm
export ASMFLAGS =
export LINKFLAGS =
export LIBS =

export BUILD_DIR = $(abspath build)

#Operating system stuff
export TARGET = i686-elf
export TARGET_CFLAGS = -std=c99 -g
export TARGET_CC = $(TARGET)-gcc
export TARGET_CXX = $(TARGET)-g++
export TARGET_LD = $(TARGET)-gcc
export TARGET_ASM = nasm
export TARGET_ASMFLAGS =
export TARGET_LINKFLAGS =
export TARGET_LIBS =

#Toolchain
BINUTILS_VERSION = 2.47
GCC_VERSION = 13.5.0

BINUTILS_URL = https://ftp.gnu.org/gnu/binutils/binutils-$(BINUTILS_VERSION).tar.xz
GCC_URL = https://ftp.gnu.org/gnu/gcc/gcc-$(GCC_VERSION)/gcc-$(GCC_VERSION).tar.xz

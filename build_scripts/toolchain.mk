TOOLCHAIN_PREFIX = $(abspath toolchain/$(TARGET))
export PATH := $(TOOLCHAIN_PREFIX)/bin:$(PATH)

toolchain: toolchain_binutils toolchain_gcc

BINUTILS_SRC = toolchain/binutils-$(BINUTILS_VERSION)
BINUTILS_BUILD = toolchain/binutils-build-$(BINUTILS_VERSION)

toolchain_binutils:
	mkdir -p toolchain
	cd toolchain && wget -nc $(BINUTILS_URL)
	cd toolchain && tar -xf binutils-$(BINUTILS_VERSION).tar.xz
	mkdir -p $(BINUTILS_BUILD)
	cd $(BINUTILS_BUILD) && ../../$(BINUTILS_SRC)/configure \
		--prefix="$(TOOLCHAIN_PREFIX)"	\
		--target=$(TARGET)		\
		--with-sysroot			\
		--disable-nls			\
		--disable-werror
	$(MAKE) -j8 -C $(BINUTILS_BUILD)
	$(MAKE) -C $(BINUTILS_BUILD) install

GCC_SRC = toolchain/gcc-$(GCC_VERSION)
GCC_BUILD = toolchain/gcc-build-$(GCC_VERSION)

toolchain_gcc: toolchain_binutils
	cd toolchain && wget -nc $(GCC_URL)
	cd toolchain && tar -xf gcc-$(GCC_VERSION).tar.xz
	mkdir -p $(GCC_BUILD)
	cd $(GCC_BUILD) && ../../$(GCC_SRC)/configure \
		--prefix="$(TOOLCHAIN_PREFIX)"  \
		--target=$(TARGET)              \
		--disable-nls                   \
		--enable-languages=c,c++	\
		--without-headers

	$(MAKE) -j8 -C $(GCC_BUILD) all-gcc all-target-libgcc
	$(MAKE) -C $(GCC_BUILD) install-gcc install-target-libgcc

#Cleaning up
clean-toolchain:
	rm -rf $(GCC_BUILD) $(GCC_SRC) $(BINUTILS_BUILD) $(BINUTILS_SRC)

clean-toolchain-all:
	rm -rf toolchain/*

.PHONY: toolchain toolchain_binutils toolchain_gcc clean-toolchain clean-toolchain-all

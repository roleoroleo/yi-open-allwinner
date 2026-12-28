# vo-aacenc (VisualOn AAC encoder, Apache 2.0) as a static library for avd.
# Sources: https://github.com/mstorsjo/vo-aacenc, fetched by init.avd_libvoaac;
# the source list of its Makefile.am with ARMv7 NEON.

SRC := vo-aacenc

CFLAGS := -O2 -pipe -march=armv7-a -mfpu=neon-vfpv4 -mfloat-abi=hard -marm \
    -I$(SRC)/aacenc/inc -I$(SRC)/aacenc/basic_op -I$(SRC)/common/include -D__unused= \
    -DARMV5E -DARMV7Neon -DARM_INASM -DARMV5_INASM -DARMV6_INASM -w

C_SRCS := common/cmnMemory.c aacenc/basic_op/basicop2.c aacenc/basic_op/oper_32b.c \
    $(addprefix aacenc/src/,aac_rom.c aacenc.c aacenc_core.c adj_thr.c band_nrg.c bit_cnt.c \
    bitbuffer.c bitenc.c block_switch.c channel_map.c dyn_bits.c grp_data.c interface.c line_pe.c \
    memalign.c ms_stereo.c pre_echo_control.c psy_configuration.c psy_main.c qc_main.c quantize.c \
    sf_estim.c spreading.c stat_bits.c tns.c transform.c)
S_SRCS := $(addprefix aacenc/src/asm/,ARMV5E/AutoCorrelation_v5.s ARMV5E/CalcWindowEnergy_v5.s \
    ARMV5E/band_nrg_v5.s ARMV7/PrePostMDCT_v7.s ARMV7/R4R8First_v7.s ARMV7/Radix4FFT_v7.s)
OBJS := $(addprefix obj/,$(C_SRCS:.c=.o) $(S_SRCS:.s=.o))

all: libvo-aacenc.a

libvo-aacenc.a: $(OBJS)
	rm -f $@
	$(AR) rcs $@ $^

obj/%.o: $(SRC)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

obj/%.o: $(SRC)/%.s
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf obj libvo-aacenc.a

.PHONY: all clean

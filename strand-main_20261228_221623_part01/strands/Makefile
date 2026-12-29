# 
#      _____  __                           __
#     / ___/ / /_ _____ ____ _ ____   ____/ /
#     \__ \ / __// ___// __ `// __ \ / __  / 
#    ___/ // /_ / /   / /_/ // / / // /_/ /  
#   /____/ \__//_/    \__,_//_/ /_/ \__,_/   
#                                            
#   Copyright (©) Strand Games 2023.
# 
#   This program is free software: you can redistribute it and/or modify it
#   under the terms of the GNU Lesser General Public License (LGPL) as published
#   by the Free Software Foundation, either version 3 of the License, or (at
#   your option) any later version.
#  
#   This program is distributed in the hope that it will be useful, but WITHOUT
#   ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
#   FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License
#   for more details.
#  
#   You should have received a copy of the GNU Lesser General Public License
#   along with this program. If not, see <http://www.gnu.org/licenses/>.
#  
#  
#   info@strandgames.com
#

#WINDOWS=1
#LINUX=1
#MACOS=1

ifndef WINDOWS
ifndef LINUX
ifndef MACOS
$(error Supply either WINDOWS=1 or LINUX=1 or MACOS=1)
endif
endif
endif

ifdef WINDOWS
CC = gcc -static 
CXX = g++ -std=c++17 -static
TARGET = strands.exe
OBJDIR := obj
endif

ifdef LINUX
CC = gcc -static 
CXX = g++ -std=c++17 -static
TARGET = strands
OBJDIR := obj
endif

ifdef MACOS
CC = clang
CXX = clang++ -std=c++17
TARGET = strands
OBJDIR := osx
endif

TOP = ..
IFIDIR := $(TOP)/ifi
COMMONDIR := $(TOP)/common
WEBP_DIR = $(TOP)/tools/libwebp
SOURCES = resamplemix.cpp imwebpenc.cpp imwebp.cpp strands.cpp head.cpp list.cpp tree.cpp blob.cpp parsectx.cpp klstrandi.cpp klsat.cpp sat.cpp porter2.c imstbi.cpp scramble.cpp region.cpp gpc.c

WEBPSRC = \
    $(WEBP_DIR)/src/dec/alpha_dec.c \
    $(WEBP_DIR)/src/dec/buffer_dec.c \
    $(WEBP_DIR)/src/dec/frame_dec.c \
    $(WEBP_DIR)/src/dec/idec_dec.c \
    $(WEBP_DIR)/src/dec/io_dec.c \
    $(WEBP_DIR)/src/dec/quant_dec.c \
    $(WEBP_DIR)/src/dec/tree_dec.c \
    $(WEBP_DIR)/src/dec/vp8_dec.c \
    $(WEBP_DIR)/src/dec/vp8l_dec.c \
    $(WEBP_DIR)/src/dec/webp_dec.c \
	\
    $(WEBP_DIR)/src/dsp/alpha_processing.c \
    $(WEBP_DIR)/src/dsp/cpu.c \
    $(WEBP_DIR)/src/dsp/dec.c \
    $(WEBP_DIR)/src/dsp/dec_clip_tables.c \
    $(WEBP_DIR)/src/dsp/filters.c \
    $(WEBP_DIR)/src/dsp/lossless.c \
    $(WEBP_DIR)/src/dsp/rescaler.c \
    $(WEBP_DIR)/src/dsp/upsampling.c \
    $(WEBP_DIR)/src/dsp/yuv.c \
	\
    $(WEBP_DIR)/src/utils/bit_reader_utils.c \
    $(WEBP_DIR)/src/utils/color_cache_utils.c \
    $(WEBP_DIR)/src/utils/filters_utils.c \
    $(WEBP_DIR)/src/utils/huffman_utils.c \
    $(WEBP_DIR)/src/utils/quant_levels_dec_utils.c \
    $(WEBP_DIR)/src/utils/random_utils.c \
    $(WEBP_DIR)/src/utils/rescaler_utils.c \
    $(WEBP_DIR)/src/utils/thread_utils.c \
    $(WEBP_DIR)/src/utils/utils.c 


WEBPSRCSSE = \
    $(WEBP_DIR)/src/dsp/alpha_processing_sse41.c \
    $(WEBP_DIR)/src/dsp/dec_sse41.c \
    $(WEBP_DIR)/src/dsp/filters_sse2.c \
    $(WEBP_DIR)/src/dsp/upsampling_sse41.c \
    $(WEBP_DIR)/src/dsp/yuv_sse41.c \
    $(WEBP_DIR)/src/dsp/lossless_sse41.c \
    $(WEBP_DIR)/src/dsp/alpha_processing_sse2.c \
    $(WEBP_DIR)/src/dsp/dec_sse2.c \
    $(WEBP_DIR)/src/dsp/upsampling_sse2.c \
    $(WEBP_DIR)/src/dsp/yuv_sse2.c \
    $(WEBP_DIR)/src/dsp/lossless_sse2.c

#    $(WEBP_DIR)/src/dsp/rescaler_sse2.c \


WEBPSRCNEON = \
    $(WEBP_DIR)/src/dsp/alpha_processing_neon.c  \
    $(WEBP_DIR)/src/dsp/dec_neon.c  \
    $(WEBP_DIR)/src/dsp/filters_neon.c  \
    $(WEBP_DIR)/src/dsp/upsampling_neon.c  \
    $(WEBP_DIR)/src/dsp/yuv_neon.c \
    $(WEBP_DIR)/src/dsp/rescaler_neon.c \
    $(WEBP_DIR)/src/dsp/lossless_neon.c \

WEBPSRCNEONENC = \
    $(WEBP_DIR)/src/dsp/cost_neon.c \
    $(WEBP_DIR)/src/dsp/enc_neon.c \
    $(WEBP_DIR)/src/dsp/lossless_enc_neon.c \
    $(WEBP_DIR)/sharpyuv/sharpyuv_neon.c \

WEBPSRCENC = \
	$(WEBP_DIR)/src/enc/alpha_enc.c \
	$(WEBP_DIR)/src/enc/analysis_enc.c \
	$(WEBP_DIR)/src/enc/backward_references_cost_enc.c \
	$(WEBP_DIR)/src/enc/backward_references_enc.c \
	$(WEBP_DIR)/src/enc/config_enc.c \
	$(WEBP_DIR)/src/enc/cost_enc.c \
	$(WEBP_DIR)/src/enc/filter_enc.c \
	$(WEBP_DIR)/src/enc/frame_enc.c \
	$(WEBP_DIR)/src/enc/histogram_enc.c \
	$(WEBP_DIR)/src/enc/iterator_enc.c \
	$(WEBP_DIR)/src/enc/near_lossless_enc.c \
	$(WEBP_DIR)/src/enc/picture_csp_enc.c \
	$(WEBP_DIR)/src/enc/picture_enc.c \
	$(WEBP_DIR)/src/enc/picture_psnr_enc.c \
	$(WEBP_DIR)/src/enc/picture_rescale_enc.c \
	$(WEBP_DIR)/src/enc/picture_tools_enc.c \
	$(WEBP_DIR)/src/enc/predictor_enc.c \
	$(WEBP_DIR)/src/enc/quant_enc.c \
	$(WEBP_DIR)/src/enc/syntax_enc.c \
	$(WEBP_DIR)/src/enc/token_enc.c \
	$(WEBP_DIR)/src/enc/tree_enc.c \
	$(WEBP_DIR)/src/enc/vp8l_enc.c \
	$(WEBP_DIR)/src/enc/webp_enc.c \
	$(WEBP_DIR)/src/enc/enc_sse2.c \
	$(WEBP_DIR)/src/enc/enc_sse41.c \
        $(WEBP_DIR)/src/utils/bit_writer_utils.c \
        $(WEBP_DIR)/src/utils/huffman_encode_utils.c \
        $(WEBP_DIR)/src/utils/quant_levels_utils.c \
	$(WEBP_DIR)/src/dsp/enc.c \
	$(WEBP_DIR)/src/dsp/lossless_enc.c \
	$(WEBP_DIR)/src/dsp/lossless_enc_sse2.c \
	$(WEBP_DIR)/src/dsp/ssim.c \
	$(WEBP_DIR)/src/dsp/ssim_sse2.c \
	$(WEBP_DIR)/src/dsp/cost.c \
	$(WEBP_DIR)/src/dsp/cost_sse2.c \
	$(WEBP_DIR)/sharpyuv/sharpyuv.c \
	$(WEBP_DIR)/sharpyuv/sharpyuv_sse2.c \
	$(WEBP_DIR)/sharpyuv/sharpyuv_cpu.c \
	$(WEBP_DIR)/sharpyuv/sharpyuv_gamma.c \
	$(WEBP_DIR)/sharpyuv/sharpyuv_dsp.c \
	$(WEBP_DIR)/sharpyuv/sharpyuv_csp.c


SOURCES += $(WEBPSRC) $(WEBPSRCSSE) $(WEBPSRCENC)
WEBPDEFS += -DWEBP_REDUCE_SIZE -I$(WEBP_DIR)
CFLAGS = -I. -I$(IFIDIR) -I$(COMMONDIR) $(WEBPDEFS) -DLOGGING

ifdef MACOS
SOURCES += $(WEBPSRCNEON) $(WEBPSRCNEONENC)
CPPFLAGS += -Wno-shorten-64-to-32
endif

OBJS = $(addprefix $(OBJDIR)/, $(addsuffix .o, $(basename $(notdir $(SOURCES)))))
OPTFLAGS = -O2 #-DNDEBUG

CFLAGS += -Wall -Wformat -Wno-switch -fvisibility=hidden -Wno-deprecated-declarations -Wno-array-bounds $(OPTFLAGS)
CPPFLAGS += $(CFLAGS) -fno-rtti -fno-exceptions -fvisibility-inlines-hidden -Wno-c++11-narrowing $(OPTFLAGS) -DSTANDALONE


##---------------------------------------------------------------------
## BUILD RULES
##---------------------------------------------------------------------

$(OBJDIR)/%.o:%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:%.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(IFIDIR)/%.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(WEBP_DIR)/src/dec/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(WEBP_DIR)/src/dsp/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(WEBP_DIR)/src/utils/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(WEBP_DIR)/src/enc/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(WEBP_DIR)/sharpyuv/%.c
	$(CC) $(CFLAGS) -c -o $@ $<


all:	$(TARGET)
	@echo Build complete for $(TARGET)

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(TARGET): $(OBJDIR) $(OBJS) Makefile
	$(CXX) -o $@ $(OBJS) $(LIBS) $(LDFLAGS)

.PHONY: clean tags

depend: .depend

# not works
#.depend: $(SOURCES)
#	rm -f "$@"
#	$(CXX) $(CPPFLAGS) -MM $^ > "$@"

#include .depend

clean:
	rm -f $(TARGET) $(OBJS) *~

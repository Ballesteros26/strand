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

# comment this out to remove spine
#USESPINE=1
USEMPG=1
#USEDEMO=1

#default to web
ifndef WINDOWS
ifndef LINUX
EMCC=1
endif
endif

ifdef WINDOWS
CC = gcc -static 
CXX = g++ -std=c++17 -static 
TARGET = game.exe
THREADS=1
OBJDIR := obj
#USEDEMO=1
endif

ifdef LINUX
CC = gcc
CXX = g++ -std=c++17
TARGET = game
THREADS=1
USEDEMO=1
OBJDIR := obj
endif

ifdef EMCC
CC = emcc
CXX = em++ -std=c++17
WEB_DIR = web
TARGET = $(WEB_DIR)/index.html
OBJDIR := wobj
endif

TOP = ../..
IMGUI_DIR = $(TOP)/tools/imgui
KLDIR = $(TOP)/strands
SRCDIR = $(KLDIR)/imgui
IFIDIR := $(TOP)/ifi
ICONSDIR = $(TOP)/tools/IconFontCppHeaders
FTDIR=$(TOP)/tools/freetype-2.13.1
KLSRC = $(KLDIR)/head.cpp $(KLDIR)/list.cpp $(KLDIR)/sat.cpp $(KLDIR)/tree.cpp $(KLDIR)/kl.cpp $(KLDIR)/blob.cpp $(KLDIR)/parsectx.cpp $(KLDIR)/klstrandi.cpp $(KLDIR)/klsat.cpp $(KLDIR)/porter2.c $(KLDIR)/strands.cpp  $(IFIDIR)/ifiglue.cpp
SOURCES = $(SRCDIR)/main.cpp $(KLDIR)/region.cpp $(SRCDIR)/settings.cpp
SOURCES += $(IMGUI_DIR)/imgui.cpp $(IMGUI_DIR)/imgui_draw.cpp $(IMGUI_DIR)/imgui_tables.cpp $(IMGUI_DIR)/imgui_widgets.cpp $(IMGUI_DIR)/misc/imgui_freetype.cpp $(SRCDIR)/stb_vorbis.c $(KLDIR)/imwebp.cpp $(KLDIR)/imstbi.cpp $(KLDIR)/resamplemix.cpp $(KLDIR)/scramble.cpp $(SRCDIR)/earcut.cpp $(SRCDIR)/reporter.cpp $(SRCDIR)/buttonx.cpp
SOURCES += $(KLSRC)
SOKDIR := $(TOP)/tools/sokol
COMMONDIR := $(TOP)/common
IFIDEFS := -DIFI_BUILD -DIFI_STATIC -DIFI_HANDLE_CHOICE
VORBDEFS := -DSTB_VORBIS_MAX_CHANNELS=2 -DSTB_VORBIS_NO_PULLDATA_API
WEBP_DIR = $(TOP)/tools/libwebp
MPG_DIR=$(TOP)/tools/pl_mpeg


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
    $(WEBP_DIR)/src/dsp/upsampling_sse41.c \
    $(WEBP_DIR)/src/dsp/yuv_sse41.c \
    $(WEBP_DIR)/src/dsp/lossless_sse41.c \

WEBPSRCSSE2 = \
    $(WEBP_DIR)/src/dsp/alpha_processing_sse2.c \
    $(WEBP_DIR)/src/dsp/dec_sse2.c \
    $(WEBP_DIR)/src/dsp/filters_sse2.c \
    $(WEBP_DIR)/src/dsp/upsampling_sse2.c \
    $(WEBP_DIR)/src/dsp/yuv_sse2.c \
    $(WEBP_DIR)/src/dsp/lossless_sse2.c \

#    $(WEBP_DIR)/src/dsp/rescaler_sse2.c \


SOURCES += $(WEBPSRC)
WEBPDEFS += -DWEBP_REDUCE_SIZE -I$(WEBP_DIR)

SOKFLAGS = -I$(SOKDIR) -I$(SOKDIR)/util #-DSOKOLOLD
CFLAGS = -I.. -I$(IMGUI_DIR) -I$(IFIDIR) -I$(COMMONDIR) -I$(IMGUI_DIR)/backends $(IFIDEFS) $(SOKFLAGS) -I$(FTDIR)/include $(WEBPDEFS) -I$(ICONSDIR) -DUSETAINT

ifdef WINDOWS
SOURCES += $(WEBPSRCSSE) $(WEBPSRCSSE2)
CFLAGS += -I$(TOP)/tools/cpp-httplib
LDFLAGS += -lws2_32
endif

ifdef LINUX
SOURCES += $(WEBPSRCSSE) $(WEBPSRCSSE2)
endif

SPINEDIR = $(TOP)/tools/spine-cpp
SPINE = $(SPINEDIR)/src/spine
SPINESRC =  \
    $(SRCDIR)/sspine.cpp \
    $(SPINE)/Animation.cpp \
    $(SPINE)/AnimationState.cpp \
    $(SPINE)/AnimationStateData.cpp \
    $(SPINE)/Atlas.cpp \
    $(SPINE)/AtlasAttachmentLoader.cpp \
    $(SPINE)/Attachment.cpp \
    $(SPINE)/AttachmentLoader.cpp \
    $(SPINE)/AttachmentTimeline.cpp \
    $(SPINE)/Bone.cpp \
    $(SPINE)/BoneData.cpp \
    $(SPINE)/BoundingBoxAttachment.cpp \
    $(SPINE)/ClippingAttachment.cpp \
    $(SPINE)/ColorTimeline.cpp \
    $(SPINE)/ConstraintData.cpp \
    $(SPINE)/CurveTimeline.cpp \
    $(SPINE)/DeformTimeline.cpp \
    $(SPINE)/DrawOrderTimeline.cpp \
    $(SPINE)/Event.cpp \
    $(SPINE)/EventData.cpp \
    $(SPINE)/EventTimeline.cpp \
    $(SPINE)/Extension.cpp \
    $(SPINE)/IkConstraint.cpp \
    $(SPINE)/IkConstraintData.cpp \
    $(SPINE)/IkConstraintTimeline.cpp \
    $(SPINE)/Json.cpp \
    $(SPINE)/LinkedMesh.cpp \
    $(SPINE)/MathUtil.cpp \
    $(SPINE)/MeshAttachment.cpp \
    $(SPINE)/PathAttachment.cpp \
    $(SPINE)/PathConstraint.cpp \
    $(SPINE)/PathConstraintData.cpp \
    $(SPINE)/PathConstraintMixTimeline.cpp \
    $(SPINE)/PathConstraintPositionTimeline.cpp \
    $(SPINE)/PathConstraintSpacingTimeline.cpp \
    $(SPINE)/PointAttachment.cpp \
    $(SPINE)/RTTI.cpp \
    $(SPINE)/RegionAttachment.cpp \
    $(SPINE)/RotateTimeline.cpp \
    $(SPINE)/ScaleTimeline.cpp \
    $(SPINE)/ShearTimeline.cpp \
    $(SPINE)/Skeleton.cpp \
    $(SPINE)/SkeletonBinary.cpp \
    $(SPINE)/SkeletonBounds.cpp \
    $(SPINE)/SkeletonClipping.cpp \
    $(SPINE)/SkeletonData.cpp \
    $(SPINE)/SkeletonJson.cpp \
    $(SPINE)/Skin.cpp \
    $(SPINE)/Slot.cpp \
    $(SPINE)/SlotData.cpp \
    $(SPINE)/SpineObject.cpp \
    $(SPINE)/TextureLoader.cpp \
    $(SPINE)/Timeline.cpp \
    $(SPINE)/TransformConstraint.cpp \
    $(SPINE)/TransformConstraintData.cpp \
    $(SPINE)/TransformConstraintTimeline.cpp \
    $(SPINE)/TranslateTimeline.cpp \
    $(SPINE)/Triangulator.cpp \
    $(SPINE)/Log.cpp \
    $(SPINE)/Updatable.cpp \
    $(SPINE)/VertexAttachment.cpp \
    $(SPINE)/VertexEffect.cpp

ifdef USESPINE
SOURCES += $(SPINESRC)
CFLAGS += -I$(SPINEDIR)/include -DUSESPINE
endif


MPGSRC = \
    $(SRCDIR)/immpeg.cpp

ifdef USEMPG
CFLAGS += -I$(MPG_DIR) -DUSEMPG
SOURCES += $(MPGSRC)
endif

FTSRC =  \
    $(FTDIR)/src/base/ftbase.c  \
    $(FTDIR)/src/base/ftsystem.c \
    $(FTDIR)/src/base/ftinit.c \
    $(FTDIR)/src/base/ftdebug.c \
    $(FTDIR)/src/base/ftsynth.c \
    $(FTDIR)/src/base/ftbitmap.c \
    $(FTDIR)/src/base/ftmm.c \
    $(FTDIR)/src/base/ftbbox.c \
    $(FTDIR)/src/base/ftglyph.c \
    $(FTDIR)/src/base/ftstroke.c \
    $(FTDIR)/src/truetype/truetype.c \
    $(FTDIR)/src/smooth/smooth.c \
    $(FTDIR)/src/autofit/autofit.c \
    $(FTDIR)/src/gzip/ftgzip.c \
    $(FTDIR)/src/lzw/ftlzw.c \
    $(FTDIR)/src/sfnt/sfnt.c \
    $(FTDIR)/src/psnames/psnames.c \


SOURCES += $(FTSRC)
CFLAGS += -I$(FTDIR)/include
FTCFLAGS = -DFT2_BUILD_LIBRARY 

ifdef USEDEMO
SOURCES += $(IMGUI_DIR)/imgui_demo.cpp
CFLAGS += -DUSE_DEMO
endif

CFLAGS += -DIMGUI_DISABLE_OBSOLETE_FUNCTIONS -DIMGUI_DISABLE_OBSOLETE_KEYIO

OBJS = $(addprefix $(OBJDIR)/, $(addsuffix .o, $(basename $(notdir $(SOURCES)))))
OPTFLAGS = -Os

CFLAGS += -Wall -Wformat -Wno-switch -Wno-unknown-pragmas -Wno-array-bounds -fvisibility=hidden -Wno-deprecated-declarations

ifdef EMCC
SOKFLAGS += -DSOKOL_GLES3
EMS += -s ASYNCIFY=1
EMS += -s ALLOW_MEMORY_GROWTH=1
EMS += -s USE_WEBGL2=1
EMS += -s STACK_SIZE=128kb
#EMS += -s ASSERTIONS=1
#EMS += -s "EXPORTED_FUNCTIONS=['_main','_reload_story']"
#EMS += -s "EXPORTED_RUNTIME_METHODS=['allocateUTF8']"

LDFLAGS += -lidbfs.js
LDFLAGS += --preload-file $(WEB_DIR)/fontlist.txt@fontlist.txt
LDFLAGS += --preload-file ../init.kl@init.kl
LDFLAGS += --preload-file audio/click.ogg@audio/click.ogg

CFLAGS += $(OPTFLAGS) -DNDEBUG -DREPORTING -DUSERDEBUG
#CFLAGS += $(OPTFLAGS) -DLOGGING -DUSERDEBUG
LIBS += $(EMS) --pre-js $(SRCDIR)/pre.js
LDFLAGS += --shell-file $(SRCDIR)/shell.html $(OPTFLAGS)
endif

ifdef WINDOWS
# for release
#NOCONSOLE = -mwindows -DNDEBUG -DREPORTING -DKEYONLY
# for demo
#NOCONSOLE = -mwindows -DNDEBUG -DKEYONLY
# for debug
NOCONSOLE = -DLOGGING 
SOKFLAGS += -DSOKOL_GLCORE
LDFLAGS += $(NOCONSOLE) -lkernel32 -luser32 -lshell32 -lgdi32 -lole32 -lz
CFLAGS += -DIMGUI_ENABLE_FREETYPE $(NOCONSOLE)
#CFLAGS += $(OPTFLAGS)
CFLAGS += -O2
CPPFLAGS += -Wno-class-memaccess
endif

ifdef LINUX
SOKFLAGS += -DSOKOL_GLCORE
LDFLAGS += -lGL -lX11 -lXcursor -lXi -lasound 
CFLAGS += -DIMGUI_ENABLE_FREETYPE -DLOGGING
#CFLAGS += -O2 -DKEYONLY
#CFLAGS += -g
CPPFLAGS += -Wno-class-memaccess
endif

ifdef THREADS
CFLAGS += -DLOG_MT -pthread
LDFLAGS += -pthread
else
CFLAGS += -DCOOP
endif

CPPFLAGS += $(CFLAGS) -fno-rtti -fno-exceptions -fvisibility-inlines-hidden


##---------------------------------------------------------------------
## BUILD RULES
##---------------------------------------------------------------------

$(OBJDIR)/%.o:%.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(IMGUI_DIR)/%.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(IMGUI_DIR)/backends/%.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(IMGUI_DIR)/misc/freetype/%.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(KLDIR)/%.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(KLDIR)/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(IFIDIR)/%.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(SPINE)/%.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(SRCDIR)/%.cpp
	$(CXX) $(CPPFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(WEBP_DIR)/src/dec/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(WEBP_DIR)/src/dsp/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(WEBP_DIR)/src/utils/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

$(OBJDIR)/%.o:$(FTDIR)/src/base/%.c
	$(CC) $(CFLAGS) -c -o $@ $< $(FTCFLAGS)

$(OBJDIR)/%.o:$(FTDIR)/src/truetype/%.c
	$(CC) $(CFLAGS) -c -o $@ $< $(FTCFLAGS)

$(OBJDIR)/%.o:$(FTDIR)/src/smooth/%.c
	$(CC) $(CFLAGS) -c -o $@ $< $(FTCFLAGS)

$(OBJDIR)/%.o:$(FTDIR)/src/autofit/%.c
	$(CC) $(CFLAGS) -c -o $@ $< $(FTCFLAGS)

$(OBJDIR)/%.o:$(FTDIR)/src/gzip/%.c
	$(CC) $(CFLAGS) -c -o $@ $< $(FTCFLAGS)

$(OBJDIR)/%.o:$(FTDIR)/src/lzw/%.c
	$(CC) $(CFLAGS) -c -o $@ $< $(FTCFLAGS)

$(OBJDIR)/%.o:$(FTDIR)/src/sfnt/%.c
	$(CC) $(CFLAGS) -c -o $@ $< $(FTCFLAGS)

$(OBJDIR)/%.o:$(FTDIR)/src/psnames/%.c
	$(CC) $(CFLAGS) -c -o $@ $< $(FTCFLAGS)


all:	$(TARGET)
	@echo Build complete for $(TARGET)

$(WEB_DIR):
	mkdir -p $@
	mkdir -p $(WEB_DIR)/fonts
	mkdir -p $(WEB_DIR)/audio
	mkdir -p $(WEB_DIR)/images

$(WEB_DIR)/fontlist.txt: $(WEB_DIR)
	ls -1 $(SRCDIR)/fonts > $(WEB_DIR)/fontlist.txt

$(OBJDIR):
	mkdir -p $(OBJDIR)

ifdef EMCC
$(TARGET): $(WEB_DIR) $(OBJDIR) $(OBJS) Makefile $(WEB_DIR)/fontlist.txt
	$(CXX) -o $@ $(OBJS) $(LIBS) $(LDFLAGS)
	cp -v $(SRCDIR)/fonts/*.ttf $(WEB_DIR)/fonts
	cp -v $(SRCDIR)/favicon.ico $(WEB_DIR)
	cp -v $(SRCDIR)/shell-async.html $(WEB_DIR)/index.html
else
$(TARGET): $(OBJDIR) $(OBJS) Makefile
	$(CXX) -o $@ $(OBJS) $(LIBS) $(LDFLAGS)
endif

$(OBJDIR)/stb_vorbis.o:$(SRCDIR)/stb_vorbis.c
	$(CC) $(CFLAGS) $(VORBDEFS) -c -o $@ $<


.PHONY: clean tags

ifdef EMCC
clean:
	rm -rf $(TARGET) $(WEB_DIR) $(OBJS) *~
else
clean:
	rm -f $(TARGET) $(OBJS) *~
endif

tags:
	ctags -e *.h *.cpp *.c ../{*.h,*.cpp} ../../common/*.h ../../tools/sokol/*.h ../../tools/sokol/util/sokol_imgui.h ../../ifi/*.h ../../tools/imgui/{*.h,*.cpp} ../../tools/imgui/misc/freetype/{*.h,*.cpp} $(FTDIR)/include/freetype/*.h ../../tools/spine-cpp/include/spine/*.h  ../../tools/spine-cpp/src/spine/*.cpp $(WEBP_DIR)/src/{dec/*.h,dec/*.c,webp/*.h}  ../../tools/IconFontCppHeaders/*.h ../../tools/cpp-httplib/*.h ../../tools/pl_mpeg/*.h



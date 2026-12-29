
set(CMAKE_VERBOSE_MAKEFILE TRUE CACHE BOOL "" FORCE)

#message(WARNING "Hello World")

if(CMAKE_BUILD_TYPE MATCHES "Debug")
add_compile_definitions(LOGGING)
elseif((CMAKE_BUILD_TYPE MATCHES "Release") OR (CMAKE_BUILD_TYPE MATCHES "RelWithDebInfo"))
add_compile_definitions(NDEBUG)  # might not be needed
add_compile_definitions(REPORTING)
add_compile_definitions(KEYONLY) # release do not run plain stories
else()
message(FATAL_ERROR "Unknown build type " ${CMAKE_BUILD_TYPE})
endif()

set(SOKOL_DIR "${TOP}/tools/sokol")
set(IMGUI_DIR "${TOP}/tools/imgui")
set(KLDIR "${TOP}/strands")
set(SRCDIR "${KLDIR}/imgui")
set(IFIDIR "${TOP}/ifi")
set(ICONSDIR "${TOP}/tools/IconFontCppHeaders")
set(FTDIR "${TOP}/tools/freetype-2.13.1")
set(COMMONDIR "${TOP}/common")
set(WEBP_DIR "${TOP}/tools/libwebp")
#set(SPINEDIR "${TOP}/tools/spine-cpp")
set(HTTP_DIR "${TOP}/tools/cpp-httplib")
set(MPG_DIR "${TOP}/tools/pl_mpeg")

# addition common flags
set(XFLAGS "-fvisibility=hidden -Wall -Wformat -Wno-switch -Wno-shorten-64-to-32 -Wno-deprecated-declarations")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${XFLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${XFLAGS} -std=c++17 -fno-rtti -fno-exceptions -fvisibility-inlines-hidden -Wno-c++11-narrowing")

if (${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
    add_executable(strand)
    add_compile_definitions(SOKOL_METAL)

# big sur
# NOTE: this is also in the cmakefile.
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.5" CACHE STRING "Minimum OS X deployment version" FORCE)

# snow leopard 10.6
# catalina 10.15
# High sierra 10.13
#set(CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "Minimum OS X deployment version" FORCE)

# sets at top level but not at target?
set(CMAKE_OSX_ARCHITECTURES "$(ARCHS_STANDARD)")

set_target_properties(strand PROPERTIES XCODE_ATTRIBUTE_ARCHS[variant=Release] $(ARCHS_STANDARD) CACHE STRING "" FALSE)

#    set(CMAKE_XCODE_ATTRIBUTE_ARCHS[variant=Debug] "$(NATIVE_ARCH_ACTUAL)")
#    set(CMAKE_XCODE_ATTRIBUTE_ARCHS[variant=MinSizeRel] "$(ARCHS_STANDARD)")
#    set(CMAKE_XCODE_ATTRIBUTE_ARCHS[variant=RelWithDebInfo] "$(ARCHS_STANDARD)")
#    set(CMAKE_XCODE_ATTRIBUTE_ARCHS[variant=Release] "$(ARCHS_STANDARD)")
#    set(CMAKE_XCODE_ATTRIBUTE_ONLY_ACTIVE_ARCH "$<IF:$<CONFIG:Debug>,YES,NO>")

#set_target_properties(myproj PROPERTIES XCODE_ATTRIBUTE_WHATEVER "some value")
#set(CMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM "VWFG49VM3R")

elseif(CMAKE_SYSTEM_NAME MATCHES "iOS")
    add_executable(strand)
    add_compile_definitions(SOKOL_METAL)
elseif(CMAKE_SYSTEM_NAME MATCHES "Linux")
    message(WARNING "Error cmakefile add linux")
elseif(CMAKE_SYSTEM_NAME MATCHES "Windows")
    message(WARNING "Error cmakefile add windows")
elseif(CMAKE_SYSTEM_NAME MATCHES "Android")
    add_library(strand SHARED)    
    add_compile_definitions(SOKOL_GLES3 ANDROID)
else()
    message(FATAL_ERROR "Error cmakefile system unknown")
endif()


add_compile_definitions(
        LOG_MT
        SOKOL_NO_DEPRECATED
        IMGUI_ENABLE_FREETYPE
        IMGUI_DISABLE_OBSOLETE_FUNCTIONS
        IMGUI_DISABLE_OBSOLETE_KEYIO
#        USESPINE
        USEMPG
        USERDEBUG
        USETAINT
        IFI_BUILD IFI_STATIC
        IFI_HANDLE_CHOICE
        )

#target_compile_options(strand PRIVATE "$<$<CXX_COMPILER_ID:Clang>:-g>")

target_include_directories(strand PRIVATE
      "${PROJECT_SOURCE_DIR}"
      "${SOKOL_DIR}"
      "${IMGUI_DIR}"
      "${SOKOL_DIR}/util"
       ${FTDIR}/include
       ${HTTP_DIR}
       ${MPG_DIR}
      )

target_sources(strand PRIVATE
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
#        ${IMGUI_DIR}/imgui_demo.cpp
        ${IMGUI_DIR}/misc/freetype/imgui_freetype.cpp
        )

# sources from strand

target_include_directories(strand PRIVATE
      ${IFIDIR}
      ${COMMONDIR}
      )

target_sources(strand PRIVATE
        ${KLDIR}/head.cpp
        ${KLDIR}/list.cpp
        ${KLDIR}/sat.cpp
        ${KLDIR}/tree.cpp
        ${KLDIR}/kl.cpp
        ${KLDIR}/blob.cpp
        ${KLDIR}/parsectx.cpp
        ${KLDIR}/klstrandi.cpp
        ${KLDIR}/klsat.cpp
        ${KLDIR}/porter2.c
        ${KLDIR}/strands.cpp
        ${IFIDIR}/ifiglue.cpp
        )

# imgui
target_include_directories(strand PRIVATE
      ${ICONSDIR}
      ${KLDIR}
      ${WEBP_DIR}
      ${FTDIR}/include
      )

add_compile_definitions(STB_VORBIS_MAX_CHANNELS=2 STB_VORBIS_NO_PULLDATA_API)
target_sources(strand PRIVATE
        ${SRCDIR}/main.cpp
        ${KLDIR}/region.cpp
        ${SRCDIR}/settings.cpp
        ${SRCDIR}/stb_vorbis.c
        ${KLDIR}/imwebp.cpp
        ${KLDIR}/imstbi.cpp
        ${KLDIR}/resamplemix.cpp
        ${KLDIR}/scramble.cpp
#        ${SRCDIR/earcut.cpp
        ${SRCDIR}/reporter.cpp
        ${SRCDIR}/buttonx.cpp
        ${SRCDIR}/immpeg.cpp
       )

# freetype

add_compile_definitions(FT2_BUILD_LIBRARY)

target_sources(strand PRIVATE
    ${FTDIR}/src/base/ftbase.c  
    ${FTDIR}/src/base/ftsystem.c 
    ${FTDIR}/src/base/ftinit.c 
    ${FTDIR}/src/base/ftdebug.c 
    ${FTDIR}/src/base/ftsynth.c 
    ${FTDIR}/src/base/ftbitmap.c 
    ${FTDIR}/src/base/ftmm.c 
    ${FTDIR}/src/base/ftbbox.c 
    ${FTDIR}/src/base/ftglyph.c 
    ${FTDIR}/src/base/ftstroke.c 
    ${FTDIR}/src/truetype/truetype.c 
    ${FTDIR}/src/smooth/smooth.c 
    ${FTDIR}/src/autofit/autofit.c 
    ${FTDIR}/src/gzip/ftgzip.c 
    ${FTDIR}/src/lzw/ftlzw.c 
    ${FTDIR}/src/sfnt/sfnt.c 
    ${FTDIR}/src/psnames/psnames.c 
    )

# webp
add_compile_definitions(WEBP_REDUCE_SIZE)

target_sources(strand PRIVATE
   ${WEBP_DIR}/src/dec/alpha_dec.c 
    ${WEBP_DIR}/src/dec/buffer_dec.c 
    ${WEBP_DIR}/src/dec/frame_dec.c 
    ${WEBP_DIR}/src/dec/idec_dec.c 
    ${WEBP_DIR}/src/dec/io_dec.c 
    ${WEBP_DIR}/src/dec/quant_dec.c 
    ${WEBP_DIR}/src/dec/tree_dec.c 
    ${WEBP_DIR}/src/dec/vp8_dec.c 
    ${WEBP_DIR}/src/dec/vp8l_dec.c 
    ${WEBP_DIR}/src/dec/webp_dec.c 
    ${WEBP_DIR}/src/dsp/alpha_processing.c 
    ${WEBP_DIR}/src/dsp/cpu.c 
    ${WEBP_DIR}/src/dsp/dec.c 
    ${WEBP_DIR}/src/dsp/dec_clip_tables.c 
    ${WEBP_DIR}/src/dsp/filters.c 
    ${WEBP_DIR}/src/dsp/lossless.c 
    ${WEBP_DIR}/src/dsp/rescaler.c 
    ${WEBP_DIR}/src/dsp/upsampling.c 
    ${WEBP_DIR}/src/dsp/yuv.c 
    ${WEBP_DIR}/src/utils/bit_reader_utils.c 
    ${WEBP_DIR}/src/utils/color_cache_utils.c 
    ${WEBP_DIR}/src/utils/filters_utils.c 
    ${WEBP_DIR}/src/utils/huffman_utils.c 
    ${WEBP_DIR}/src/utils/quant_levels_dec_utils.c 
    ${WEBP_DIR}/src/utils/random_utils.c 
    ${WEBP_DIR}/src/utils/rescaler_utils.c 
    ${WEBP_DIR}/src/utils/thread_utils.c 
    ${WEBP_DIR}/src/utils/utils.c
    
    ${WEBP_DIR}/src/dsp/alpha_processing_neon.c 
    ${WEBP_DIR}/src/dsp/dec_neon.c 
    ${WEBP_DIR}/src/dsp/filters_neon.c 
    ${WEBP_DIR}/src/dsp/upsampling_neon.c 
    ${WEBP_DIR}/src/dsp/yuv_neon.c 
    ${WEBP_DIR}/src/dsp/rescaler_neon.c 
    ${WEBP_DIR}/src/dsp/lossless_neon.c

    ${WEBP_DIR}/src/dsp/alpha_processing_sse2.c 
    ${WEBP_DIR}/src/dsp/dec_sse2.c 
    ${WEBP_DIR}/src/dsp/filters_sse2.c 
    ${WEBP_DIR}/src/dsp/upsampling_sse2.c 
    ${WEBP_DIR}/src/dsp/yuv_sse2.c 
    ${WEBP_DIR}/src/dsp/rescaler_sse2.c 
    ${WEBP_DIR}/src/dsp/lossless_sse2.c

    ${WEBP_DIR}/src/dsp/alpha_processing_sse41.c 
    ${WEBP_DIR}/src/dsp/dec_sse41.c 
    ${WEBP_DIR}/src/dsp/upsampling_sse41.c 
    ${WEBP_DIR}/src/dsp/yuv_sse41.c 
    ${WEBP_DIR}/src/dsp/lossless_sse41.c
    )

#[[  // comment out spine source
#spine
#set(SPINE "${SPINEDIR}/src/spine")

target_include_directories(strand PRIVATE
      ${SPINEDIR}/include
      )

target_sources(strand PRIVATE
    ${SRCDIR}/sspine.cpp 
    ${SPINE}/Animation.cpp 
    ${SPINE}/AnimationState.cpp 
    ${SPINE}/AnimationStateData.cpp 
    ${SPINE}/Atlas.cpp 
    ${SPINE}/AtlasAttachmentLoader.cpp 
    ${SPINE}/Attachment.cpp 
    ${SPINE}/AttachmentLoader.cpp 
    ${SPINE}/AttachmentTimeline.cpp 
    ${SPINE}/Bone.cpp 
    ${SPINE}/BoneData.cpp 
    ${SPINE}/BoundingBoxAttachment.cpp 
    ${SPINE}/ClippingAttachment.cpp 
    ${SPINE}/ColorTimeline.cpp 
    ${SPINE}/ConstraintData.cpp 
    ${SPINE}/CurveTimeline.cpp 
    ${SPINE}/DeformTimeline.cpp 
    ${SPINE}/DrawOrderTimeline.cpp 
    ${SPINE}/Event.cpp 
    ${SPINE}/EventData.cpp 
    ${SPINE}/EventTimeline.cpp 
    ${SPINE}/Extension.cpp 
    ${SPINE}/IkConstraint.cpp 
    ${SPINE}/IkConstraintData.cpp 
    ${SPINE}/IkConstraintTimeline.cpp 
    ${SPINE}/Json.cpp 
    ${SPINE}/LinkedMesh.cpp 
    ${SPINE}/MathUtil.cpp 
    ${SPINE}/MeshAttachment.cpp 
    ${SPINE}/PathAttachment.cpp 
    ${SPINE}/PathConstraint.cpp 
    ${SPINE}/PathConstraintData.cpp 
    ${SPINE}/PathConstraintMixTimeline.cpp 
    ${SPINE}/PathConstraintPositionTimeline.cpp 
    ${SPINE}/PathConstraintSpacingTimeline.cpp 
    ${SPINE}/PointAttachment.cpp 
    ${SPINE}/RTTI.cpp 
    ${SPINE}/RegionAttachment.cpp 
    ${SPINE}/RotateTimeline.cpp 
    ${SPINE}/ScaleTimeline.cpp 
    ${SPINE}/ShearTimeline.cpp 
    ${SPINE}/Skeleton.cpp 
    ${SPINE}/SkeletonBinary.cpp 
    ${SPINE}/SkeletonBounds.cpp 
    ${SPINE}/SkeletonClipping.cpp 
    ${SPINE}/SkeletonData.cpp 
    ${SPINE}/SkeletonJson.cpp 
    ${SPINE}/Skin.cpp 
    ${SPINE}/Slot.cpp 
    ${SPINE}/SlotData.cpp 
    ${SPINE}/SpineObject.cpp 
    ${SPINE}/TextureLoader.cpp 
    ${SPINE}/Timeline.cpp 
    ${SPINE}/TransformConstraint.cpp 
    ${SPINE}/TransformConstraintData.cpp 
    ${SPINE}/TransformConstraintTimeline.cpp 
    ${SPINE}/TranslateTimeline.cpp 
    ${SPINE}/Triangulator.cpp 
    ${SPINE}/Log.cpp 
    ${SPINE}/Updatable.cpp 
    ${SPINE}/VertexAttachment.cpp 
    ${SPINE}/VertexEffect.cpp
)
]]

if(CMAKE_SYSTEM_NAME MATCHES "Android")
# Configure libraries CMake uses to link your target library.
target_link_libraries(strand
        # EGL and other dependent libraries required for drawing
        # and interacting with Android system
        EGL
        GLESv3
#        jnigraphics
        android
        aaudio
        log)
endif()        


if(CMAKE_SYSTEM_NAME STREQUAL Darwin)
  	target_compile_options(strand PRIVATE -x objective-c++)
    target_link_libraries(strand PUBLIC
        "-framework QuartzCore"
        "-framework AudioToolbox"
        "-framework Cocoa"
        "-framework MetalKit"
        "-framework Metal")
elseif(CMAKE_SYSTEM_NAME STREQUAL iOS)
    target_compile_options(strand PRIVATE -x objective-c++)

#target_link_options(strand PUBLIC "-Wl,-F/Applications/Xcode.app/Contents/Developer/Platforms/iPhoneOS.platform/Developer/SDKs/iPhoneOS18.1.sdk/System/Library/Frameworks")

    target_link_libraries(strand PUBLIC
        "-framework Foundation"
        "-framework UIKit"
        "-framework QuartzCore"
        "-framework AudioToolbox"
        "-framework AvFoundation"
        "-framework MetalKit"
        "-framework Metal")

     set_xcode_property(strand PRODUCT_BUNDLE_IDENTIFIER "com.voidware.teapot" All)
     set_target_properties(strand PROPERTIES
#        XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "iPhone Developer: voidware"
        MACOSX_BUNDLE_INFO_PLIST "${SRCDIR}/ios/plist.in"
#        MACOSX_BUNDLE_BUNDLE_NAME "com.voidware.teapot"


         RESOURCE "${SRCDIR}/ios/LaunchScreen.storyboard;${SRCDIR}/ios/strandlogo-w512.png")   
else()     
endif()

if(CMAKE_SYSTEM_NAME STREQUAL Darwin)
    target_link_options(strand PRIVATE LINKER:-dead_strip)
endif()


# explicitly strip dead code
#if (CMAKE_C_COMPILER_ID MATCHES "Clang" AND NOT CMAKE_SYSTEM_NAME STREQUAL Emscripten AND NOT CMAKE_SYSTEM_NAME MATCHES "Android")
#    target_link_options(strand PRIVATE LINKER:-dead_strip)
#endif()


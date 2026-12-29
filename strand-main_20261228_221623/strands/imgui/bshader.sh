SHDC=../../tools/sokol/sokol-tools-bin/bin/win32/sokol-shdc
#$SHDC --help
SHADERS=glsl430:glsl300es:metal_macos:metal_ios:metal_sim
$SHDC -i imgui-anim.glsl -o imgui-anim.glsl.h -l $SHADERS -m spine
$SHDC -i mpeg.glsl -o mpeg.glsl.h -l $SHADERS -m mpg
$SHDC -i taint.glsl -o taint.glsl.h -l $SHADERS -m taint

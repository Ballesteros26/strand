set TOP=..\..
set INC=-I%TOP%/common
g++ %INC% -DLOGGING -static -O2 -o trizx trizx.cpp


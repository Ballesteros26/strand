REM Edit the next line to locate your strand build directory
set SDK=..\..
set BIN=%SDK%\bin
mkdir bin
mkdir bin\images
mkdir bin\audio
copy /Y %SDK%\src\init.kl bin
copy /Y %BIN%\web\fontlist.txt bin
xcopy /E /I /Y %BIN%\web\fonts bin\fonts
copy /Y %BIN%\audio\click.ogg bin\audio
%BIN%\strands -bin 
move /Y story.stz bin
copy /Y %BIN%\game.exe bin
%STR%\strands -j -genmeta -o bin/images -imagepath images -oa bin/audio
move /Y imagemeta.json bin
bin\game -d 3


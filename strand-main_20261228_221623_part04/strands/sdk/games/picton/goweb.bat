REM Edit the next line to locate your strand build directory
set SDK=..\..
set BIN=%SDK%\bin
mkdir web
mkdir web\images
mkdir web\audio
xcopy /E /I /Y %BIN%\web web
%BIN%\strands -bin 
move /Y story.stz web
%BIN%\strands -j -genmeta -web -res 1800 -o web/images -imagepath images -oa web/audio
move /Y imagemeta.json web
start http://localhost/index.html
%SDK%\bin\civetweb -listening_ports 80 -document_root web

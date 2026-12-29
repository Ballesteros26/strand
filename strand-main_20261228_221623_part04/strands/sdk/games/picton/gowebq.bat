REM Edit the next line to locate your strand build directory
set SDK=..\..
set BIN=%SDK%\bin
%BIN%\strands -bin 
move /Y story.stz web
start http://localhost/index.html
%SDK%\bin\civetweb -listening_ports 80 -document_root web

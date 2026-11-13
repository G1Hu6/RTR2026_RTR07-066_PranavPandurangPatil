cl.exe /c /EHsc New_OGL.c
rc.exe OGL.rc
link.exe New_OGL.obj OGL.res User32.lib GDI32.lib /SUBSYSTEM:WINDOWS
New_OGL.exe

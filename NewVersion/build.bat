set files=src\glad.c src\main.c src\engine\global.c src\engine\render\render.c src\engine\render\render_init.c
set libs=C:\Dev\lib\SDL3.lib C:\Dev\lib\SDL2_mixer.lib C:\Dev\lib\freetype.lib

CL /Zi /I C:\include /I C:\Dev\include %files% /link %libs% /OUT:myGame.exe /MACHINE:X64

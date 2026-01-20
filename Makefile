default:
	gcc raylib.c -o main -lGL -lm -lpthread -ldl -lrt -lX11 -Llib -Iinclude -lraylib

raylib:
	gcc raylib.c -o main -lGL -lm -lpthread -ldl -lrt -lX11 -Llib -Iinclude -lraylib

tui:
	gcc tui.c -o main 

run: 
	gcc raylib.c -o main -lGL -lm -lpthread -ldl -lrt -lX11 -Llib -Iinclude -lraylib && ./main

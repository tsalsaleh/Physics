CC = gcc
TARGET = Physics
CFLAGS = -Wall -pedantic-errors -lm
PATHTORAYLIB = C:\raylib\raylib\src
LINK = -L C:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm
$(TARGET): $(TARGET).c
	$(CC) $(TARGET).c -o $(TARGET) -I $(PATHTORAYLIB) $(LINK) $(CFLAGS)
clean:
	del $(TARGET).exe #del because it is being run on windows
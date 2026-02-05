CC=g++
CFLAGS= -Wall -c 
OBJ = ./obj
SRC = ./src
INC = ./include
BIN = ./bin
OBJS = $(OBJ)/main.o $(OBJ)/HashStopWords.o $(OBJ)/ListaEncadeadaStopWords.o $(OBJ)/StopWords.o $(OBJ)/Hash.o $(OBJ)/ListaMsmChave.o $(OBJ)/ListaMsmPalavra.o $(OBJ)/Indice.o 
HDRS = $(INC)/Msgassert.h $(INC)/HashStopWords.h $(INC)/ListaEncadeadaStopWords.h $(INC)/StopWords.h $(INC)/Hash.h $(INC)/ListaMsmChave.h $(INC)/ListaMsmPalavra.h $(INC)/Indice.h 
CFLAGS = -Wall -c -I$(INC)

EXE = $(BIN)/buscar

all: $(EXE)

$(BIN)/buscar : $(OBJS)
	$(CC) -o $(BIN)/buscar $(OBJS) $(LIBS)

$(OBJ)/main.o: $(SRC)/main.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/main.o $(SRC)/main.cpp

$(OBJ)/HashStopWords.o: $(SRC)/HashStopWords.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/HashStopWords.o $(SRC)/HashStopWords.cpp

$(OBJ)/ListaEncadeadaStopWords.o: $(SRC)/ListaEncadeadaStopWords.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/ListaEncadeadaStopWords.o $(SRC)/ListaEncadeadaStopWords.cpp

$(OBJ)/StopWords.o: $(SRC)/StopWords.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/StopWords.o $(SRC)/StopWords.cpp

$(OBJ)/Hash.o: $(SRC)/Hash.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/Hash.o $(SRC)/Hash.cpp

$(OBJ)/ListaMsmChave.o: $(SRC)/ListaMsmChave.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/ListaMsmChave.o $(SRC)/ListaMsmChave.cpp

$(OBJ)/ListaMsmPalavra.o: $(SRC)/ListaMsmPalavra.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/ListaMsmPalavra.o $(SRC)/ListaMsmPalavra.cpp

$(OBJ)/Indice.o: $(SRC)/Indice.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/Indice.o $(SRC)/Indice.cpp

clean:
	rm  $(EXE) $(OBJS)

# ./bin/buscar -i consulta1 -o ranking1 -c teste -s StopWords
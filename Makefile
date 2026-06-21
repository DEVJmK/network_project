CC = gcc
CFLAGS = -Wall
LDFLAGS = -lpthread

all: quiz_serv quiz_clnt

quiz_serv: quiz_serv.c quiz_bank.h
	$(CC) $(CFLAGS) quiz_serv.c -o quiz_serv $(LDFLAGS)

quiz_clnt: quiz_clnt.c
	$(CC) $(CFLAGS) quiz_clnt.c -o quiz_clnt $(LDFLAGS)

clean:
	rm -f quiz_serv quiz_clnt

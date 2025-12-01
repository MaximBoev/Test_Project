#include "MySTDIO.h"

static FILE *stdio_stream;

static int put_char(char c, FILE *f) { return Serial.write(c); }
static int get_char(FILE *f) { while (!Serial.available()); return Serial.read(); }

void STDIO_Init(unsigned long baud) {
    Serial.begin(baud);
    stdio_stream = fdevopen(put_char, get_char);
    stdin  = stdio_stream;
    stdout = stdio_stream;
}

bool stdioHasData(){
	return Serial.available() > 0;
}

String stdioGetString(){
	return Serial.readStringUntil('\n');
}

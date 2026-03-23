#define SER 7    // pin 7 a SER del 74HC595
#define RCLK 8   // pin 8 a RCLK del 74HC595
#define SRCLK 9  // pin 9 a SRCLK del 74HC595
#define pulsador 10
int contador_s = 0, contador_m = 0, contador_i = 0, contador_k = 0, contador_o = 0;
int contador_u = 0, contador_d = 0, contador_c = 0, contador_mi = 0;
int num = 0;
unsigned int current_time = millis();
unsigned int previous_time = 0;

enum State {
  state_mil,
  state_cen,
  state_dec,
  state_uni,
  state_m,
  state_i,
  state_s,
  state_k,
  state_o
};

State currentState = state_uni;
int letras[15][8] = {
  { //0
    B00000000,
    B11111111,
    B10000011,
    B10001101,
    B10110001,
    B11000001,
    B11111111,
    B00000000 },
  { //1
    B00000000,
    B10000000,
    B10000100,
    B10000010,
    B11111111,
    B10000000,
    B10000000,
    B00000000 },
  { //2
    B00000000,
    B11111001,
    B10001001,
    B10001001,
    B10001001,
    B10001001,
    B11111111,
    B00000000 },
  { //3
    B00000000,
    B10001001,
    B10001001,
    B10001001,
    B10001001,
    B10001001,
    B11111111,
    B00000000 },
  { //4
    B00000000,
    B00011111,
    B10010000,
    B10010000,
    B10010000,
    B10010000,
    B11111111,
    B00000000 },
  { //5
    B00000000,
    B10011111,
    B10010001,
    B10010001,
    B10010001,
    B10010001,
    B11110001,
    B00000000 },
  { //6
    B00000000,
    B11111111,
    B10010001,
    B10010001,
    B10010001,
    B10010001,
    B11110001,
    B00000000 },
  { //7
    B00000000,
    B00000001,
    B00000001,
    B00000001,
    B00000001,
    B00000001,
    B11111111,
    B00000000 },
  { //8
    B00000000,
    B11111111,
    B10011001,
    B10011001,
    B10011001,
    B10011001,
    B11111111,
    B00000000 },
  { //9
    B00000000,
    B00011111,
    B10010001,
    B10010001,
    B10010001,
    B10010001,
    B11111111,
    B00000000 },
  { //M
    B00000000,
    B11111111,
    B00000010,
    B00000100,
    B00000100,
    B00000010,
    B11111111,
    B00000000 },
  { //I
    B00000000,
    B10000001,
    B10000001,
    B11111111,
    B11111111,
    B10000001,
    B10000001,
    B00000000 },
  { //S
    B00000000,
    B10001111,
    B10001001,
    B10001001,
    B10001001,
    B10001001,
    B11111001,
    B00000000 },
  { //K
    B00000000,
    B11111111,
    B00010010,
    B00011000,
    B00100100,
    B01000010,
    B10000001,
    B00000000 },
  { //O
    B00000000,
    B11111111,
    B10000001,
    B10000001,
    B10000001,
    B10000001,
    B11111111,
    B00000000 }
};


void setup() {
  pinMode(SER, OUTPUT);    // pin establecido como salida
  pinMode(RCLK, OUTPUT);   // pin establecido como salida
  pinMode(SRCLK, OUTPUT);  // pin establecido como salida
  pinMode(pulsador, INPUT);
}

void loop() {
  int digitos[4];
  int valorPulsador = digitalRead(pulsador), digito = 0;
  current_time = millis();
  previous_time = 0;
  if (valorPulsador == HIGH) {
    int tiempo = (current_time - previous_time);
    switch (currentState) {

      case state_mil:
        contador_s = 0;
        if (contador_mi == 0) {
          digitos[3] = tiempo % 10;
          tiempo = tiempo / 10;
          digito = digitos[3];
          for (int i = 0; i < 8; i++) {
            digitalWrite(RCLK, LOW);
            shiftOut(SER, SRCLK, MSBFIRST, letras[digito][i]);
            digitalWrite(RCLK, HIGH);
            delay(6);
          }
          currentState = state_cen;
        } else if (contador_mi == 1) {
          currentState = state_uni;
          contador_u = 0;
        }
        contador_mi++;
        break;
      case state_cen:
        if (contador_c == 0) {
          digitos[2] = tiempo % 10;
          tiempo = tiempo / 10;
          digito = digitos[2];
          contador_mi = 0;
          currentState = state_mil;
        } else if (contador_c == 1) {
          for (int i = 0; i < 8; i++) {
            digitalWrite(RCLK, LOW);
            shiftOut(SER, SRCLK, MSBFIRST, letras[digito][i]);
            digitalWrite(RCLK, HIGH);
            delay(6);
          }
          currentState = state_dec;
        } else if (contador_c == 2) {
          for (int i = 0; i < 8; i++) {
            digitalWrite(RCLK, LOW);
            shiftOut(SER, SRCLK, MSBFIRST, letras[digito][i]);
            digitalWrite(RCLK, HIGH);
            delay(6);
          }
          currentState = state_mil;
        }
        contador_c++;
        break;

      case state_dec:
        if (contador_d == 0) {
          digitos[1] = tiempo % 10;
          tiempo = tiempo / 10;
          digito = digitos[1];
          contador_c = 0;
          currentState = state_cen;
        } else if (contador_d == 1) {
          for (int i = 0; i < 8; i++) {
            digitalWrite(RCLK, LOW);
            shiftOut(SER, SRCLK, MSBFIRST, letras[digito][i]);
            digitalWrite(RCLK, HIGH);
            delay(6);
          }
          currentState = state_uni;
        } else if (contador_d == 2) {
          for (int i = 0; i < 8; i++) {
            digitalWrite(RCLK, LOW);
            shiftOut(SER, SRCLK, MSBFIRST, letras[digito][i]);
            digitalWrite(RCLK, HIGH);
            delay(6);
          }
          currentState = state_cen;
        }
        contador_d++;
        break;


      case state_uni:
        if (contador_u == 0) {
          digitos[0] = tiempo % 10;
          tiempo = tiempo / 10;
          digito = digitos[0];
          contador_d = 0;
          currentState = state_dec;
        } else if (contador_u == 1) {
          for (int i = 0; i < 8; i++) {
            digitalWrite(RCLK, LOW);
            shiftOut(SER, SRCLK, MSBFIRST, letras[digito][i]);
            digitalWrite(RCLK, HIGH);
            delay(6);
          }
          currentState = state_m;
        } else if (contador_u == 2) {
          for (int i = 0; i < 8; i++) {
            digitalWrite(RCLK, LOW);
            shiftOut(SER, SRCLK, MSBFIRST, letras[digito][i]);
            digitalWrite(RCLK, HIGH);
            delay(6);
          }
          currentState = state_dec;
        } else if (contador_u == 3) {
          digitos[0] = tiempo % 10;
          tiempo = tiempo / 10;
          digito = digitos[0];
          currentState = state_dec;
        }
        contador_u++;
        break;



      case state_m:
        for (int i = 0; i < 8; i++) {
          digitalWrite(RCLK, LOW);
          shiftOut(SER, SRCLK, MSBFIRST, letras[10][i]);
          digitalWrite(RCLK, HIGH);
          delay(6);
        }
        if (contador_m == 0) {
          currentState = state_i;
        } else {
          currentState = state_uni;
        }
        contador_m++;
        break;

      case state_i:
        for (int i = 0; i < 8; i++) {
          digitalWrite(RCLK, LOW);
          shiftOut(SER, SRCLK, MSBFIRST, letras[11][i]);
          digitalWrite(RCLK, HIGH);
          delay(6);
        }
        if (contador_i == 0) {
          currentState = state_s;
        } else {
          currentState = state_m;
        }
        contador_i++;
        break;
      case state_s:
        for (int i = 0; i < 8; i++) {
          digitalWrite(RCLK, LOW);
          shiftOut(SER, SRCLK, MSBFIRST, letras[12][i]);
          digitalWrite(RCLK, HIGH);
          delay(6);
        }

        if (contador_s == 0) {
          currentState = state_k;
        } else if (contador_s == 1) {
          currentState = state_mil;
        } else if (contador_s == 3) {
          currentState = state_o;
        }
        contador_s++;
        break;
      case state_k:
        for (int i = 0; i < 8; i++) {
          digitalWrite(RCLK, LOW);
          shiftOut(SER, SRCLK, MSBFIRST, letras[13][i]);
          digitalWrite(RCLK, HIGH);
          delay(6);
        }
        if (contador_k == 0) {
          currentState = state_o;
        } else {
          currentState = state_s;
        }
        contador_k++;
        break;
      case state_o:
        for (int i = 0; i < 8; i++) {
          digitalWrite(RCLK, LOW);
          shiftOut(SER, SRCLK, MSBFIRST, letras[14][i]);
          digitalWrite(RCLK, HIGH);
          delay(6);
        }
        if (contador_o == 0) {
          currentState = state_s;
        } else {
          currentState = state_k;
        }
        contador_o++;
        break;
    }
    previous_time = current_time;
    current_time = millis();
  }
}
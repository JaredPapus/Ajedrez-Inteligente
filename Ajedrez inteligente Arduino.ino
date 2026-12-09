const int fila1[] = {
  2, 3, 4, 5, 6, 7, 8, 9
};

const int fila2[] = {
  10, 11, 12, 13, 22, 23, 24, 25
};

const int cantidad = 8;

// =====================================
// ESTADOS
// =====================================

bool esperandoBlancas = false;
bool esperandoNegras = false;
bool modoPosicionInicial = false;

byte indiceMovimiento = 0;

// =====================================
// CASILLAS ACTIVAS
// =====================================

byte casillasFilas[4];
byte casillasColumnas[4];

byte numeroCasillas = 0;

// =====================================
// TIPOS DE MOVIMIENTO
// =====================================

#define NORMAL 0
#define CAPTURA 1
#define ENROQUE 2

struct Movimiento {
  char turno;
  byte filaOrigen;
  byte columnaOrigen;
  byte filaDestino;
  byte columnaDestino;
  const char* descripcion;
  byte tipo;
};

// =====================================
// APERTURA: RUY LOPEZ
// =====================================
//
// FILAS: 1=0, 2=1, 3=2, 4=3, 5=4, 6=5, 7=6, 8=7
// COLUMNAS: A=0, B=1, C=2, D=3, E=4, F=5, G=6, H=7
//
// Formato: turno, filaOrigen, colOrigen, filaDestino, colDestino
//
// =====================================

const Movimiento movimientos[] = {

  {'B', 1, 4, 3, 4, "E2 -> E4", NORMAL},

  {'N', 6, 4, 4, 4, "E7 -> E5", NORMAL},

  {'B', 0, 6, 2, 5, "G1 -> F3", NORMAL},

  {'N', 7, 1, 5, 2, "B8 -> C6", NORMAL},

  {'B', 0, 5, 4, 1, "F1 -> B5", NORMAL},

  {'N', 6, 0, 5, 0, "A7 -> A6", NORMAL},

  {'B', 4, 1, 3, 0, "B5 -> A4", NORMAL},

  {'N', 7, 6, 5, 5, "G8 -> F6", NORMAL},

  {'B', 0, 4, 0, 6, "ENROQUE CORTO", ENROQUE},

  {'N', 7, 5, 6, 4, "F8 -> E7", NORMAL},

  {'B', 0, 5, 0, 4, "TORRE F1 -> E1", NORMAL},

  {'N', 6, 1, 4, 1, "B7 -> B5", NORMAL},

  {'B', 3, 0, 2, 1, "A4 -> B3", NORMAL},

  {'N', 6, 3, 5, 3, "D7 -> D6", NORMAL},

  {'B', 1, 2, 2, 2, "C2 -> C3", NORMAL},

  {'N', 7, 4, 7, 6, "ENROQUE CORTO", ENROQUE},

  {'B', 1, 7, 2, 7, "H2 -> H3", NORMAL},

  {'N', 5, 2, 4, 0, "C6 -> A5", NORMAL}

};

const byte TOTAL_MOVIMIENTOS =
  sizeof(movimientos) / sizeof(movimientos[0]);

// =====================================
// CONFIGURACION
// =====================================

void setup() {

  Serial.begin(115200);
  Serial.setTimeout(100);

  for (int i = 0; i < cantidad; i++) {

    pinMode(fila1[i], OUTPUT);
    pinMode(fila2[i], OUTPUT);

  }

  apagarTodo();

  Serial.println("==============================");
  Serial.println(" TABLERO DE AJEDREZ");
  Serial.println(" Apertura: Ruy Lopez");
  Serial.println(" Sistema preparado");
  Serial.println("==============================");

  Serial.println("Escribe I para comenzar");

}

// =====================================
// LOOP PRINCIPAL
// =====================================

void loop() {

  if (!modoPosicionInicial) {

    refrescarTablero();

  }

  if (Serial.available()) {

    String comando = Serial.readStringUntil('\n');

    comando.trim();
    comando.toUpperCase();

    if (comando == "I" || comando == "INICIAR") {

      iniciarPartida();

    }

    else if (comando == "APAGAR") {

      apagarTodo();

      numeroCasillas = 0;

      modoPosicionInicial = false;

      esperandoBlancas = false;
      esperandoNegras = false;

      indiceMovimiento = 0;

      Serial.println("Tablero apagado.");

    }

    else if (comando == "B" || comando == "N") {

      procesarTurno(comando.charAt(0));

    }

    else {

      Serial.println("Comando no reconocido.");

    }

  }

}

// =====================================
// INICIAR PARTIDA
// =====================================

void iniciarPartida() {

  apagarTodo();

  numeroCasillas = 0;

  modoPosicionInicial = false;

  indiceMovimiento = 0;

  esperandoBlancas = false;
  esperandoNegras = false;

  Serial.println("Iniciando secuencia...");

  animacionInicio();

  Serial.println("Estableciendo posicion inicial...");

  posicionInicial();

  modoPosicionInicial = true;

  Serial.println("Posicion inicial lista.");

  esperandoBlancas = true;

  Serial.println("Esperando movimiento de blancas: B");

}

// =====================================
// CONTROL DE TURNOS
// =====================================

void procesarTurno(char turno) {

  if (indiceMovimiento >= TOTAL_MOVIMIENTOS) {

    Serial.println("Apertura completada.");

    return;

  }

  char turnoEsperado =
    movimientos[indiceMovimiento].turno;

  if (turno != turnoEsperado) {

    Serial.println("Turno incorrecto.");

    if (turnoEsperado == 'B') {

      Serial.println("Esperando blancas: B");

    } else {

      Serial.println("Esperando negras: N");

    }

    return;

  }

  ejecutarMovimiento(indiceMovimiento);

  indiceMovimiento++;

  if (indiceMovimiento >= TOTAL_MOVIMIENTOS) {

    esperandoBlancas = false;
    esperandoNegras = false;

    Serial.println("==============================");
    Serial.println(" APERTURA COMPLETADA");
    Serial.println("==============================");

    return;

  }

  if (movimientos[indiceMovimiento].turno == 'B') {

    esperandoBlancas = true;
    esperandoNegras = false;

    Serial.println("Esperando blancas: B");

  } else {

    esperandoBlancas = false;
    esperandoNegras = true;

    Serial.println("Esperando negras: N");

  }

}

// =====================================
// EJECUTAR MOVIMIENTO
// =====================================

void ejecutarMovimiento(byte indice) {

  const Movimiento &m = movimientos[indice];

  Serial.println("------------------------------");

  if (m.turno == 'B') {

    Serial.print("BLANCAS: ");

  } else {

    Serial.print("NEGRAS: ");

  }

  Serial.println(m.descripcion);

  // =================================
  // ENROQUE CORTO (blancas o negras)
  // =================================

  if (m.tipo == ENROQUE) {

    byte filaRey = (m.turno == 'B') ? 0 : 7;

    if (m.turno == 'B') {

      Serial.println("Rey: E1 -> G1 | Torre: H1 -> F1");

    } else {

      Serial.println("Rey: E8 -> G8 | Torre: H8 -> F8");

    }

    byte f[4] = {filaRey, filaRey, filaRey, filaRey};

    byte c[4] = {4, 6, 7, 5};

    establecerCasillas(f, c, 4);

  }

  // =================================
  // CAPTURA
  // =================================

  else if (m.tipo == CAPTURA) {

    Serial.println("CAPTURA");

    animacionCaptura(
      m.filaDestino,
      m.columnaDestino
    );

    byte f[2] = {
      m.filaOrigen,
      m.filaDestino
    };

    byte c[2] = {
      m.columnaOrigen,
      m.columnaDestino
    };

    establecerCasillas(f, c, 2);

  }

  // =================================
  // MOVIMIENTO NORMAL
  // =================================

  else {

    byte f[2] = {
      m.filaOrigen,
      m.filaDestino
    };

    byte c[2] = {
      m.columnaOrigen,
      m.columnaDestino
    };

    establecerCasillas(f, c, 2);

  }

  Serial.println("Movimiento representado.");

  Serial.println("------------------------------");

}

// =====================================
// ESTABLECER CASILLAS
// =====================================

void establecerCasillas(
  const byte filas[],
  const byte columnas[],
  byte cantidadCasillas
) {

  apagarTodo();

  modoPosicionInicial = false;

  numeroCasillas = cantidadCasillas;

  for (byte i = 0; i < cantidadCasillas; i++) {

    casillasFilas[i] = filas[i];

    casillasColumnas[i] = columnas[i];

  }

}

// =====================================
// REFRESCO MULTIPLEXADO
// =====================================

void refrescarTablero() {

  if (numeroCasillas == 0) {

    apagarTodo();

    return;

  }

  for (byte f = 0; f < 8; f++) {

    apagarTodo();

    bool filaActiva = false;

    for (byte i = 0; i < numeroCasillas; i++) {

      if (casillasFilas[i] == f) {

        digitalWrite(
          fila2[casillasColumnas[i]],
          HIGH
        );

        filaActiva = true;

      }

    }

    if (filaActiva) {

      digitalWrite(fila1[f], HIGH);

    }

    delay(1);

  }

}

// =====================================
// ANIMACION DE CAPTURA
// =====================================

void animacionCaptura(byte fila, byte columna) {

  byte f[1] = {fila};

  byte c[1] = {columna};

  Serial.println("Animacion de captura iniciada.");

  for (int i = 0; i < 3; i++) {

    mostrarCasillasDurante(f, c, 1, 180);

    apagarTodo();

    delay(100);

  }

  for (int i = 0; i < 2; i++) {

    mostrarCasillasDurante(f, c, 1, 250);

    apagarTodo();

    delay(80);

  }

  Serial.println("Captura representada.");

}

// =====================================
// MOSTRAR CASILLAS DURANTE TIEMPO
// =====================================

void mostrarCasillasDurante(
  const byte filas[],
  const byte columnas[],
  byte n,
  unsigned long duracion
) {

  unsigned long inicio = millis();

  while (millis() - inicio < duracion) {

    for (byte f = 0; f < 8; f++) {

      apagarTodo();

      bool filaActiva = false;

      for (byte i = 0; i < n; i++) {

        if (filas[i] == f) {

          digitalWrite(
            fila2[columnas[i]],
            HIGH
          );

          filaActiva = true;

        }

      }

      if (filaActiva) {

        digitalWrite(fila1[f], HIGH);

      }

      delay(1);

    }

  }

  apagarTodo();

}

// =====================================
// APAGAR TODO
// =====================================

void apagarTodo() {

  for (int i = 0; i < 8; i++) {

    digitalWrite(fila1[i], LOW);
    digitalWrite(fila2[i], LOW);

  }

}

// =====================================
// MOSTRAR PATRON
// =====================================

void mostrarPatron(
  byte filas,
  byte columnas,
  unsigned long duracion
) {

  unsigned long inicio = millis();

  while (millis() - inicio < duracion) {

    for (int f = 0; f < 8; f++) {

      apagarTodo();

      for (int c = 0; c < 8; c++) {

        if (columnas & (1 << c)) {

          digitalWrite(fila2[c], HIGH);

        }

      }

      if (filas & (1 << f)) {

        digitalWrite(fila1[f], HIGH);

      }

      delay(1);

    }

  }

  apagarTodo();

}

// =====================================
// PULSACIONES
// =====================================

void pulsar(
  byte filas,
  byte columnas,
  int repeticiones,
  int tiempoEncendido,
  int tiempoApagado
) {

  for (int i = 0; i < repeticiones; i++) {

    mostrarPatron(
      filas,
      columnas,
      tiempoEncendido
    );

    apagarTodo();

    delay(tiempoApagado);

  }

}

// =====================================
// CASCADA CENTRAL
// =====================================

void cascadaCentral() {

  Serial.println("Fase 4: Cascada central");

  mostrarPatron(0b00011000, 0b11111111, 130);

  delay(30);

  mostrarPatron(0b00111100, 0b11111111, 130);

  delay(30);

  mostrarPatron(0b01111110, 0b11111111, 130);

  delay(30);

  mostrarPatron(0b11111111, 0b11111111, 180);

  delay(50);

  mostrarPatron(0b01111110, 0b11111111, 100);

  mostrarPatron(0b00111100, 0b11111111, 100);

  mostrarPatron(0b00011000, 0b11111111, 100);

  apagarTodo();

}

// =====================================
// CASCADA ALTERNADA
// =====================================

void cascadaAlternada() {

  Serial.println("Fase 5: Cascada alternada");

  mostrarPatron(0b00011000, 0b01010101, 100);

  mostrarPatron(0b00111100, 0b01010101, 100);

  mostrarPatron(0b01111110, 0b01010101, 100);

  mostrarPatron(0b11111111, 0b01010101, 120);

  mostrarPatron(0b00011000, 0b10101010, 100);

  mostrarPatron(0b00111100, 0b10101010, 100);

  mostrarPatron(0b01111110, 0b10101010, 100);

  mostrarPatron(0b11111111, 0b10101010, 120);

  apagarTodo();

}

// =====================================
// ANIMACION DE INICIO
// =====================================

void animacionInicio() {

  Serial.println("Fase 1: Destellos");

  pulsar(0b11111111, 0b11111111, 3, 120, 60);

  Serial.println("Fase 2: Columnas alternadas");

  pulsar(0b11111111, 0b01010101, 3, 100, 50);

  pulsar(0b11111111, 0b10101010, 3, 100, 50);

  Serial.println("Fase 3: Barrido central");

  for (int i = 0; i < 4; i++) {

    mostrarPatron(1 << (3 - i), 0b11111111, 90);

    mostrarPatron(1 << (4 + i), 0b11111111, 90);

  }

  cascadaCentral();

  cascadaAlternada();

  Serial.println("Fase 6: Pulsaciones finales");

  pulsar(0b10000001, 0b11111111, 3, 130, 50);

  pulsar(0b11000011, 0b11111111, 3, 130, 50);

  pulsar(0b11111111, 0b11111111, 2, 200, 70);

  apagarTodo();

  delay(250);

}

// =====================================
// POSICION INICIAL
// =====================================

void posicionInicial() {

  apagarTodo();

  digitalWrite(2, HIGH);
  digitalWrite(3, HIGH);

  digitalWrite(8, HIGH);
  digitalWrite(9, HIGH);

  for (int i = 0; i < 8; i++) {

    digitalWrite(fila2[i], HIGH);

  }

}
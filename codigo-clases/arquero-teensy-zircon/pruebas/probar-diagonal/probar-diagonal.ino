/* =====================================================================
   PROBAR-DIAGONAL — la ida del despeje en diagonal, mirando al frente
   IITA Salta — taller de los martes — Roboliga 2026 — 2026-12-08
   =====================================================================

   🚨 ES UNA PRUEBA, NO EL PROGRAMA DE PARTIDO. Para jugar hay que volver a
   cargar funciona/partido-0921 (ELEGIR-ESTRATEGIA.bat -> 1).

   EL PEDIDO (08/12): "un programa para probar los movimientos en diagonal
   con el robot mirando al frente, porque no lo hace bien".

   Hace SOLO LA IDA DEL DESPEJE, con la misma mezcla de ruedas que el
   partido (avanzarPersiguiendoSuave): las dos de adelante empujan para
   adelante y le suman el costado (LADO_FRENTE %), la de atras solo empuja de
   costado (LADO_TRASERA %), todo con la rampa de cada motor y con la
   correccion del giroscopio (se puede apagar). Al terminar FRENA y dice
   cuanto se torcio. Asi se ajustan los numeros hasta que vaya en diagonal SIN
   GIRAR.

   COMO SE USA
     1. Bateria PRENDIDA, cable USB, y abrir pruebas\herramientas\mirar.bat.
     2. Robot en el piso, MIRANDO AL FRENTE, con lugar (va unos 35 cm).
     3. Teclas (en la ventana negra):
          w  derecho para adelante        q  diagonal a la IZQUIERDA
          e  diagonal a la DERECHA
          < >  costado -/+ 10   (cuanto se va de costado; 0 = derecho)
          + -  avance  +/- 10   (la fuerza para adelante)
          t T  duracion -/+ 25 ms
          r R  LADO_TRASERA -/+ 1  (cuanto empuja la de atras de costado)
          i I / d D / a A  rueda IZQUIERDA / DERECHA / de ATRAS -/+ 2 %
               (100 = normal; si se tuerce SIEMPRE para el mismo lado,
               bajale un poco a la rueda que empuja de mas)
          f F  LADO_FRENTE  -/+ 1  (cuanto empujan las de adelante de costado)
          m M  rampa -/+ 5 ms      (10 cada X ms)
          g    giroscopio prendido / apagado
          ?    ver los numeros
        CUALQUIER TECLA mientras se mueve = PARAR.
     4. Cada movimiento arranca a los 1,5 s de apretar (saca la mano).

   QUE MIRAR
     - "SE TORCIO X grados a la IZQUIERDA/DERECHA": eso es lo que hay que
       llevar a casi 0. Probalo con el giroscopio APAGADO (g) para ver la
       mezcla sola: si en diagonal a la derecha gira, cambia LADO_TRASERA o
       LADO_FRENTE de a 2 y repeti, hasta que gire poco para los DOS lados.
     - Despues prendelo (g) y fijate que la correccion lo deje derecho.
     - Con regla: cuantos cm fue para adelante y cuantos de costado.
   Los numeros que queden bien se pasan al partido (LADO_TRASERA,
   LADO_FRENTE). Este programa no guarda nada: al apagarlo vuelven a los de
   arriba.
   ===================================================================== */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>

// ================================================================ LOS NUMEROS (los del partido del 08/12)
int avance       = 220;     // potenciaDespeje
int costado      = 100;     // la fuerza de costado de la diagonal (se suma a la ida)
int msIda        = 425;     // msAdelante
int LADO_FRENTE  = 50;
int LADO_TRASERA = 80;
int msRampa      = 15;      // MS_RAMPA_RUEDA_IDA: sube 10 cada este tiempo
bool conGiroscopio = true;
// 08/12: el ajuste de CADA rueda, en % (100 = normal, 90 = 10% mas lenta).
// Si una rueda empuja mas que la otra y el robot se tuerce siempre para el
// mismo lado, se baja la que empuja de mas.
int ajusteIzq = 100;        // M1, la de adelante a la IZQUIERDA
int ajusteDer = 100;        // M2, la de adelante a la DERECHA
int ajusteTras = 100;       // M3, la de ATRAS
const int PASO_RAMPA = 10;
const unsigned long MS_CUENTA = 1500;
const unsigned long MS_FRENO  = 300;

// ================================================================ PINES (ROBOT1 = el arquero)
#define INA1 2
#define INB1 5
#define PWM1 3      // M1 = IZQUIERDA (U5)
#define INA2 8
#define INB2 7
#define PWM2 6      // M2 = DERECHA (U17)
#define INA3 11
#define INB3 12
#define PWM3 4      // M3 = TRASERA (U7)
#define LED 13

// ================================================================ MOTORES (copia del partido)
void parar() {
  analogWrite(PWM1, 0); digitalWrite(INA1, 0); digitalWrite(INB1, 0);
  analogWrite(PWM2, 0); digitalWrite(INA2, 0); digitalWrite(INB2, 0);
  analogWrite(PWM3, 0); digitalWrite(INA3, 0); digitalWrite(INB3, 0);
}
void frenar() {
  digitalWrite(INA1, 0); digitalWrite(INB1, 0); analogWrite(PWM1, 255);
  digitalWrite(INA2, 0); digitalWrite(INB2, 0); analogWrite(PWM2, 255);
  digitalWrite(INA3, 0); digitalWrite(INB3, 0); analogWrite(PWM3, 255);
}
void rueda(int ina, int inb, int pwm, int v) {
  if (v > 255)  v = 255;
  if (v < -255) v = -255;
  digitalWrite(ina, v >= 0 ? 1 : 0);
  digitalWrite(inb, v >= 0 ? 0 : 1);
  analogWrite(pwm, abs(v));
}
void aplicar(int v1, int v2, int v3) {
  rueda(INA1, INB1, PWM1, (v1 * ajusteIzq) / 100);    // 08/12: con el ajuste de cada rueda
  rueda(INA2, INB2, PWM2, (v2 * ajusteDer) / 100);
  rueda(INA3, INB3, PWM3, (v3 * ajusteTras) / 100);
}

// La rampa de CADA motor (copia del partido): sube de a PASO_RAMPA cada msRampa, baja en el acto.
int ruedaActual[3] = {0, 0, 0};
unsigned long t_rampaRuedas = 0;
int pasoRueda(int actual, int objetivo, bool toca) {
  if (objetivo == 0) return 0;
  if ((actual > 0 && objetivo < 0) || (actual < 0 && objetivo > 0)) actual = 0;
  if (abs(objetivo) <= abs(actual)) return objetivo;
  if (!toca) return actual;
  int sube = abs(actual) + PASO_RAMPA;
  if (sube > abs(objetivo)) sube = abs(objetivo);
  return (objetivo > 0) ? sube : -sube;
}
void aplicarSuave(int v1, int v2, int v3) {
  unsigned long ahora = millis();
  bool toca = (ahora - t_rampaRuedas >= (unsigned long)msRampa);
  if (toca) t_rampaRuedas = ahora;
  ruedaActual[0] = pasoRueda(ruedaActual[0], v1, toca);
  ruedaActual[1] = pasoRueda(ruedaActual[1], v2, toca);
  ruedaActual[2] = pasoRueda(ruedaActual[2], v3, toca);
  aplicar(ruedaActual[0], ruedaActual[1], ruedaActual[2]);
}

// ================================================================ RUMBO (copia del partido, sus numeros del 08/12)
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28);
bool hayGiroscopo = false;
float rumboBase = -1;
const float KP_RUMBO = 2.5;
const float KI_RUMBO = 0.0;
const float LIMITE_INTEGRAL = 30.0;
const int   MAX_CORRECCION_RUMBO = 100;
const float ZONA_MUERTA_RUMBO = 1.0;
float integralRumbo = 0;
unsigned long t_ultimoControl = 0;

float rumboActual() {
  if (!hayGiroscopo) return -1;
  sensors_event_t e;
  bno.getEvent(&e);
  if (e.orientation.x == 0.0 && e.orientation.y == 0.0 && e.orientation.z == 0.0) return -1;
  return e.orientation.x;
}
float diferencia(float objetivo, float actual) {
  float d = objetivo - actual;
  while (d > 180.0)   d -= 360.0;
  while (d <= -180.0) d += 360.0;
  return d;
}
int correccionDeRumbo() {
  if (!conGiroscopio || rumboBase < 0) return 0;
  float r = rumboActual();
  if (r < 0) return 0;
  float error = diferencia(rumboBase, r);
  unsigned long ahora = millis();
  float dt = (ahora - t_ultimoControl) / 1000.0;
  t_ultimoControl = ahora;
  if (dt > 0.5) dt = 0.5;
  if (fabs(error) < ZONA_MUERTA_RUMBO) return 0;
  integralRumbo += error * dt;
  if (integralRumbo >  LIMITE_INTEGRAL) integralRumbo =  LIMITE_INTEGRAL;
  if (integralRumbo < -LIMITE_INTEGRAL) integralRumbo = -LIMITE_INTEGRAL;
  float c = error * KP_RUMBO + integralRumbo * KI_RUMBO;
  if (c >  MAX_CORRECCION_RUMBO) c =  MAX_CORRECCION_RUMBO;
  if (c < -MAX_CORRECCION_RUMBO) c = -MAX_CORRECCION_RUMBO;
  return (int)c;
}

// La ida del partido (avanzarPersiguiendoSuave): lateral + = a la DERECHA.
void irEnDiagonal(int potencia, int lateral) {
  int c  = correccionDeRumbo();
  int fr = (lateral * LADO_FRENTE)  / 100;
  int tr = (lateral * LADO_TRASERA) / 100;
  aplicarSuave(+potencia + fr + c, -potencia + fr + c, -tr + c);
}

// ================================================================ PROGRAMA
enum Fase { ESPERA, CUENTA, MOVIENDO, FRENANDO };
Fase fase = ESPERA;
unsigned long t_fase = 0;
int ladoPedido = 0;               // -1 izquierda, 0 derecho, +1 derecha
float peorTorcido = 0;            // grados, + = a la DERECHA

const char* nombreLado(int l) { return l < 0 ? "diagonal a la IZQUIERDA" : (l > 0 ? "diagonal a la DERECHA" : "DERECHO"); }

void mostrarNumeros() {
  Serial.println();
  Serial.println("=== PROBAR-DIAGONAL (la ida del despeje) ===");
  Serial.print("  avance "); Serial.print(avance);
  Serial.print("   costado "); Serial.print(costado);
  Serial.print("   duracion "); Serial.print(msIda); Serial.println(" ms");
  Serial.print("  LADO_FRENTE "); Serial.print(LADO_FRENTE);
  Serial.print("   LADO_TRASERA "); Serial.print(LADO_TRASERA);
  Serial.print("   rampa 10 cada "); Serial.print(msRampa); Serial.println(" ms");
  Serial.print("  ajuste de cada rueda: IZQ "); Serial.print(ajusteIzq);
  Serial.print("%   DER "); Serial.print(ajusteDer);
  Serial.print("%   ATRAS "); Serial.print(ajusteTras); Serial.println("%");
  Serial.print("  giroscopio: "); Serial.println(!hayGiroscopo ? "NO ESTA" : (conGiroscopio ? "PRENDIDO (corrige)" : "APAGADO (mezcla sola)"));
  Serial.println("  w derecho   q diagonal IZQ   e diagonal DER   < > costado   + - avance");
  Serial.println("  t T duracion   r R LADO_TRASERA   f F LADO_FRENTE   m M rampa   g giroscopio   ? numeros");
  Serial.println("  i I rueda IZQUIERDA -/+2%   d D rueda DERECHA -/+2%   a A rueda de ATRAS -/+2%");
  Serial.println("  Cualquier tecla mientras se mueve = PARAR.");
}

void arrancar(int lado) {
  ladoPedido = lado;
  fase = CUENTA; t_fase = millis();
  Serial.print(">>> "); Serial.print(nombreLado(lado)); Serial.println(" en 1,5 s. Saca la mano.");
}

void cambiar(int &v, int d, int lo, int hi, const char* nombre) {
  v += d; if (v < lo) v = lo; if (v > hi) v = hi;
  Serial.print("  "); Serial.print(nombre); Serial.print(" = "); Serial.println(v);
}

void setup() {
  pinMode(INA1, OUTPUT); pinMode(INB1, OUTPUT); pinMode(PWM1, OUTPUT);
  pinMode(INA2, OUTPUT); pinMode(INB2, OUTPUT); pinMode(PWM2, OUTPUT);
  pinMode(INA3, OUTPUT); pinMode(INB3, OUTPUT); pinMode(PWM3, OUTPUT);
  pinMode(LED, OUTPUT);
  parar();
  Serial.begin(19200);
  int intentos = 0;
  while (!hayGiroscopo && intentos < 10) { intentos++; hayGiroscopo = bno.begin(); if (!hayGiroscopo) delay(300); }
  if (hayGiroscopo) {
    delay(1000);
    bno.setExtCrystalUse(true);
    unsigned long t0 = millis();
    while (rumboActual() < 0 && millis() - t0 < 5000) delay(50);
  }
  delay(500);
  mostrarNumeros();
}

void loop() {
  unsigned long ahora = millis();
  int tecla = Serial.available() ? Serial.read() : -1;
  if (tecla == '\r' || tecla == '\n') tecla = -1;

  switch (fase) {
    case ESPERA:
      parar();
      digitalWrite(LED, ((ahora / 1000) % 2) ? HIGH : LOW);
      if (tecla < 0) break;
      switch (tecla) {
        case 'w': arrancar(0); break;
        case 'q': arrancar(-1); break;
        case 'e': arrancar(+1); break;
        case '>': cambiar(costado, +10, 0, 200, "costado"); break;
        case '<': cambiar(costado, -10, 0, 200, "costado"); break;
        case '+': cambiar(avance, +10, 60, 255, "avance"); break;
        case '-': cambiar(avance, -10, 60, 255, "avance"); break;
        case 'T': cambiar(msIda, +25, 100, 1500, "duracion (ms)"); break;
        case 't': cambiar(msIda, -25, 100, 1500, "duracion (ms)"); break;
        case 'R': cambiar(LADO_TRASERA, +1, 0, 150, "LADO_TRASERA"); break;
        case 'r': cambiar(LADO_TRASERA, -1, 0, 150, "LADO_TRASERA"); break;
        case 'F': cambiar(LADO_FRENTE, +1, 0, 150, "LADO_FRENTE"); break;
        case 'f': cambiar(LADO_FRENTE, -1, 0, 150, "LADO_FRENTE"); break;
        case 'M': cambiar(msRampa, +5, 5, 50, "rampa: 10 cada (ms)"); break;
        case 'm': cambiar(msRampa, -5, 5, 50, "rampa: 10 cada (ms)"); break;
        case 'I': cambiar(ajusteIzq, +2, 50, 150, "rueda IZQUIERDA (%)"); break;
        case 'i': cambiar(ajusteIzq, -2, 50, 150, "rueda IZQUIERDA (%)"); break;
        case 'D': cambiar(ajusteDer, +2, 50, 150, "rueda DERECHA (%)"); break;
        case 'd': cambiar(ajusteDer, -2, 50, 150, "rueda DERECHA (%)"); break;
        case 'A': cambiar(ajusteTras, +2, 50, 150, "rueda de ATRAS (%)"); break;
        case 'a': cambiar(ajusteTras, -2, 50, 150, "rueda de ATRAS (%)"); break;
        case 'g': conGiroscopio = !conGiroscopio;
                  Serial.println(conGiroscopio ? "  giroscopio PRENDIDO (corrige como el partido)" : "  giroscopio APAGADO (se ve la mezcla sola)"); break;
        case '?': mostrarNumeros(); break;
        default:  Serial.println("  (tecla sin uso: ? = ayuda)"); break;
      }
      break;

    case CUENTA:
      digitalWrite(LED, ((ahora / 100) % 2) ? HIGH : LOW);
      if (tecla >= 0) { parar(); fase = ESPERA; Serial.println("  cancelado: no se movio"); break; }
      if (ahora - t_fase >= MS_CUENTA) {
        rumboBase = rumboActual();
        integralRumbo = 0; t_ultimoControl = ahora;
        ruedaActual[0] = ruedaActual[1] = ruedaActual[2] = 0; t_rampaRuedas = ahora;
        peorTorcido = 0;
        fase = MOVIENDO; t_fase = ahora;
      }
      break;

    case MOVIENDO: {
      digitalWrite(LED, HIGH);
      if (tecla >= 0) { frenar(); fase = FRENANDO; t_fase = ahora; Serial.println("  PARADO con una tecla"); break; }
      float r = rumboActual();
      if (r >= 0 && rumboBase >= 0) {
        float d = diferencia(r, rumboBase);          // + = giro a la DERECHA
        if (fabs(d) > fabs(peorTorcido)) peorTorcido = d;
      }
      irEnDiagonal(avance, ladoPedido * costado);
      if (ahora - t_fase >= (unsigned long)msIda) { frenar(); fase = FRENANDO; t_fase = ahora; }
      break;
    }

    case FRENANDO:
      frenar();
      if (ahora - t_fase >= MS_FRENO) {
        parar();
        fase = ESPERA;
        float r = rumboActual();
        Serial.print("RESULTADO: "); Serial.print(nombreLado(ladoPedido));
        Serial.print(" (avance "); Serial.print(avance); Serial.print(", costado "); Serial.print(ladoPedido == 0 ? 0 : costado);
        Serial.print(", LADO_TRASERA "); Serial.print(LADO_TRASERA); Serial.print(", LADO_FRENTE "); Serial.print(LADO_FRENTE);
        Serial.print(", giroscopio "); Serial.print(conGiroscopio ? "SI" : "NO");
        Serial.print(", ruedas IZQ/DER/ATRAS "); Serial.print(ajusteIzq); Serial.print("/"); Serial.print(ajusteDer);
        Serial.print("/"); Serial.print(ajusteTras); Serial.println("%)");
        if (r < 0 || rumboBase < 0) { Serial.println("  (sin giroscopio: no se puede medir cuanto se torcio)"); break; }
        float fin = diferencia(r, rumboBase);
        Serial.print("  lo mas torcido: "); Serial.print(fabs(peorTorcido), 1);
        Serial.println(peorTorcido >= 0 ? " grados a la DERECHA" : " grados a la IZQUIERDA");
        Serial.print("  al final: "); Serial.print(fabs(fin), 1);
        Serial.println(fin >= 0 ? " grados a la DERECHA" : " grados a la IZQUIERDA");
        if (fabs(peorTorcido) <= 5) Serial.println("  BIEN: casi no giro (menos de 5 grados).");
        else Serial.println("  SE TORCIO: proba LADO_TRASERA o LADO_FRENTE de a 2 (r R f F) y repeti para los DOS lados.");
        Serial.println("  Medi con regla cuanto fue para adelante y de costado.");
      }
      break;
  }
}

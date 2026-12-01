/* =====================================================================
   RAPIDO-DERECHO — va derecho para adelante, rapido, hasta una linea blanca
   IITA Salta — taller de los martes — Roboliga 2026 — 2026-11-13
   =====================================================================

   🚨 ES UNA PRUEBA, NO EL PROGRAMA DE PARTIDO. Para jugar hay que volver a
   cargar funciona/partido-0921 (o ELEGIR-ESTRATEGIA.bat -> 1).

   EL PEDIDO DEL EQUIPO (13/11): "hace un programa que el robot vaya a una
   velocidad rapida que sea simple". Eligieron: derecho para adelante,
   hasta ver una linea blanca, a 200.

   QUE HACE
     1. Lo apoyan MIRANDO PARA DONDE TIENE QUE IR y prenden la bateria.
        Cuenta 3 s desde que se prende: el LED parpadea lento y el ultimo
        segundo rapido (manos afuera).
     2. Anota hacia donde mira (el rumbo) y mira los 3 sensores de linea
        QUIETO: el que YA ve blanco ahi NO cuenta para frenar (o esta
        arriba de una linea, o lee mal en este piso: el 13/11 el de
        adelante marcaba 760 en el verde).
     3. Va DERECHO para adelante a VELOCIDAD (200), arrancando con rampa
        (como el despeje: 0 a 200 en 0,2 s) y corrigiendo el rumbo con el
        giroscopio (lo mismo que el partido).
     4. Frena cuando un sensor que cuenta ve blanco MS_BLANCO_SEGUIDO
        seguido. Si en MS_TOPE no vio ninguna linea, frena igual.
     5. Se queda quieto. Para hacerlo de nuevo: apagar y prender la bateria.

   Todo lo de moverse (rueda, aplicar, frenar, la rampa, el rumbo y su
   correccion) es COPIA del partido (funciona/partido-0921, la 0921k), con
   los mismos numeros. Si se cambia algo aca, alla NO cambia.

   EL LED
     lento, y al final rapido   -> la cuenta: saquen las manos
     fijo                       -> va para adelante
     un destello cada 2 s       -> freno en una linea (salio bien)
     2 destellos largos, repite -> freno por el tope (no vio ninguna linea)
     3 destellos, repite        -> no arranco: ningun sensor sirve (los 3
                                   veian blanco quieto). Ponerlo en el verde.
     temblor (10 por segundo)   -> va SIN giroscopio (no se endereza)

   CON EL CABLE (MIRAR.bat o el Monitor Serie a 19200) dice que vio, en que
   sensor freno y a los cuantos ms. 🚨 Con el cable puesto y la bateria
   APAGADA arranca igual pero las ruedas no tienen fuerza: para probarlo,
   desenchufar el USB y recien ahi prender la bateria.
   ===================================================================== */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>

// ================================================================ PANEL
const int VELOCIDAD = 200;                    // fuerza del avance (255 = a fondo)
const unsigned long MS_CUENTA = 3000;         // desde que se PRENDE hasta que sale
const unsigned long MS_TOPE = 2500;           // si no ve linea en este tiempo, frena igual
const unsigned long MS_BLANCO_SEGUIDO = 10;   // blanco este tiempo seguido = linea (~1 cm a 200)
const unsigned long MS_FRENO = 300;           // freno electrico al llegar, despues suelta
int umbralBlanco = 425;                       // el del partido (medido el 2026-09-15)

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
#define LINEA_ATRAS_DER A11
#define LINEA_ATRAS_IZQ A13
#define LINEA_ADELANTE  A12

// ================================================================ MOTORES (copia del partido)
void parar() {
  analogWrite(PWM1, 0); digitalWrite(INA1, 0); digitalWrite(INB1, 0);
  analogWrite(PWM2, 0); digitalWrite(INA2, 0); digitalWrite(INB2, 0);
  analogWrite(PWM3, 0); digitalWrite(INA3, 0); digitalWrite(INB3, 0);
}

// Freno electrico: las dos patas en BAJO y el PWM al maximo (variante 2,
// medida el 2026-08-18 con pruebas/probar-freno).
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
  rueda(INA1, INB1, PWM1, v1);
  rueda(INA2, INB2, PWM2, v2);
  rueda(INA3, INB3, PWM3, v3);
}

// Arranque suave (medido el 2026-08-18: de golpe a 200 las ruedas patinan
// y el robot se tuerce). Sube 10 cada 10 ms: de 0 a 200 en 0,2 s.
const int RAMPA_MOV_PASO = 10;
const unsigned long RAMPA_MOV_MS = 10;
int potenciaRampa = 0;
unsigned long t_rampaMov = 0;

int rampa(int objetivo) {
  unsigned long ahora = millis();
  if (objetivo < potenciaRampa) {
    potenciaRampa = objetivo;
  } else if (ahora - t_rampaMov >= RAMPA_MOV_MS) {
    t_rampaMov = ahora;
    potenciaRampa += RAMPA_MOV_PASO;
    if (potenciaRampa > objetivo) potenciaRampa = objetivo;
  }
  return potenciaRampa;
}

// ================================================================ RUMBO (copia del partido)
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28);
bool hayGiroscopo = false;
bool giroscopoRespondiendo = false;
float rumboBase = -1;

const float KP_RUMBO = 5.0;
const float KI_RUMBO = 1.5;
const float LIMITE_INTEGRAL = 30.0;
const int   MAX_CORRECCION_RUMBO = 100;
const float ZONA_MUERTA_RUMBO = 1.0;
float integralRumbo = 0;
unsigned long t_ultimoControl = 0;

float rumboActual() {
  if (!hayGiroscopo) { giroscopoRespondiendo = false; return -1; }
  sensors_event_t e;
  bno.getEvent(&e);
  if (e.orientation.x == 0.0 && e.orientation.y == 0.0
      && e.orientation.z == 0.0) {
    giroscopoRespondiendo = false;       // se cayo
    return -1;
  }
  giroscopoRespondiendo = true;
  return e.orientation.x;
}

float diferencia(float objetivo, float actual) {
  float d = objetivo - actual;
  while (d > 180.0)   d -= 360.0;
  while (d <= -180.0) d += 360.0;
  return d;
}

void reiniciarCorreccion() {
  integralRumbo = 0;
  t_ultimoControl = millis();
}

// Cuanto sumarle a las TRES ruedas para que no gire (0 sin giroscopio).
int correccionDeRumbo() {
  if (rumboBase < 0) return 0;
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

// Derecho para adelante: las dos de adelante opuestas (estan espejadas), la
// de atras no empuja. Es avanzarPersiguiendo() del partido con costado 0.
void avanzarDerecho(int potencia) {
  int p = rampa(potencia);
  int c = correccionDeRumbo();
  aplicar(+p + c, -p + c, 0 + c);
}

// ================================================================ LINEA
const int N_SENSORES = 3;
const int PIN_SENSOR[N_SENSORES] = { LINEA_ADELANTE, LINEA_ATRAS_IZQ, LINEA_ATRAS_DER };
const char* NOMBRE_SENSOR[N_SENSORES] = { "ADELANTE (A12)", "ATRAS IZQ (A13)", "ATRAS DER (A11)" };
bool sensorCuenta[N_SENSORES] = { true, true, true };
unsigned long t_blancoDesde[N_SENSORES] = { 0, 0, 0 };   // 0 = no esta en blanco

// -> el numero del sensor que vio la linea (blanco MS_BLANCO_SEGUIDO seguido), o -1.
int sensorQueVioLaLinea(unsigned long ahora) {
  for (int i = 0; i < N_SENSORES; i++) {
    if (!sensorCuenta[i]) continue;
    if (analogRead(PIN_SENSOR[i]) >= umbralBlanco) {
      if (t_blancoDesde[i] == 0) t_blancoDesde[i] = ahora;
      if (ahora - t_blancoDesde[i] >= MS_BLANCO_SEGUIDO) return i;
    } else {
      t_blancoDesde[i] = 0;
    }
  }
  return -1;
}

// ================================================================ PROGRAMA
enum Fase { CUENTA, ADELANTE, FRENANDO, LLEGO, TOPE, SIN_SENSORES };
Fase fase = CUENTA;
unsigned long t_fase = 0;
unsigned long msHastaLaLinea = 0;

bool cable() { return (bool)Serial; }

void ledCuenta(unsigned long ahora) {
  unsigned long falta = (ahora >= MS_CUENTA) ? 0 : MS_CUENTA - ahora;
  unsigned long medio = (falta <= 1000) ? 100 : 400;
  digitalWrite(LED, ((ahora / medio) % 2) ? HIGH : LOW);
}

// N destellos de `largo` ms y una pausa, repitiendo cada 2 s.
void ledDestellos(unsigned long ahora, int n, unsigned long largo) {
  unsigned long t = ahora % 2000;
  unsigned long paso = largo * 2;
  bool prendido = (t < paso * (unsigned long)n) && ((t % paso) < largo);
  digitalWrite(LED, prendido ? HIGH : LOW);
}

void setup() {
  pinMode(INA1, OUTPUT); pinMode(INB1, OUTPUT); pinMode(PWM1, OUTPUT);
  pinMode(INA2, OUTPUT); pinMode(INB2, OUTPUT); pinMode(PWM2, OUTPUT);
  pinMode(INA3, OUTPUT); pinMode(INB3, OUTPUT); pinMode(PWM3, OUTPUT);
  pinMode(LED, OUTPUT);
  for (int i = 0; i < N_SENSORES; i++) pinMode(PIN_SENSOR[i], INPUT);
  parar();
  Serial.begin(19200);

  // El giroscopio: insistir (tarda en despertar) y esperar un DATO, como el partido.
  int intentos = 0;
  while (!hayGiroscopo && intentos < 10) {
    intentos++;
    hayGiroscopo = bno.begin();
    if (!hayGiroscopo) delay(300);
  }
  if (hayGiroscopo) {
    delay(1000);
    bno.setExtCrystalUse(true);
    unsigned long t0 = millis();
    while (rumboActual() < 0 && millis() - t0 < 5000) delay(50);
  }
  if (cable()) {
    Serial.println("#HOLA rapido-derecho 2026-11-13");
    Serial.print("RAPIDO-DERECHO: derecho a "); Serial.print(VELOCIDAD);
    Serial.print(" hasta una linea blanca (tope "); Serial.print(MS_TOPE);
    Serial.print(" ms). Giroscopio: "); Serial.println(giroscopoRespondiendo ? "SI" : "NO (va sin enderezarse)");
  }
  fase = CUENTA; t_fase = 0;   // la cuenta cuenta desde que se prendio
}

void loop() {
  unsigned long ahora = millis();

  switch (fase) {
    case CUENTA: {
      parar();
      ledCuenta(ahora);
      if (ahora < MS_CUENTA) break;
      // Quieto, antes de salir: el sensor que YA ve blanco no cuenta.
      int cuentan = 0;
      for (int i = 0; i < N_SENSORES; i++) {
        int v = analogRead(PIN_SENSOR[i]);
        sensorCuenta[i] = (v < umbralBlanco);
        t_blancoDesde[i] = 0;
        if (sensorCuenta[i]) cuentan++;
        if (cable()) {
          Serial.print("  sensor "); Serial.print(NOMBRE_SENSOR[i]); Serial.print(" = "); Serial.print(v);
          Serial.println(sensorCuenta[i] ? "  (verde: cuenta)" : "  (YA ve blanco quieto: NO cuenta)");
        }
      }
      if (cuentan == 0) {
        if (cable()) Serial.println("NO ARRANCO: los 3 sensores ven blanco quieto. Ponelo en el verde.");
        fase = SIN_SENSORES; t_fase = ahora;
        break;
      }
      rumboBase = rumboActual();     // -1 sin giroscopio: va sin corregir
      reiniciarCorreccion();
      potenciaRampa = 0; t_rampaMov = ahora;
      if (cable()) { Serial.print(">>> SALE. Rumbo "); Serial.println(rumboBase, 1); }
      fase = ADELANTE; t_fase = ahora;
      break;
    }

    case ADELANTE: {
      digitalWrite(LED, HIGH);
      if (!giroscopoRespondiendo && ((ahora / 50) % 2)) digitalWrite(LED, LOW);   // temblor: sin giroscopio
      int s = sensorQueVioLaLinea(ahora);
      if (s >= 0) {
        frenar();
        msHastaLaLinea = ahora - t_fase;
        if (cable()) {
          Serial.print("LINEA: la vio el sensor "); Serial.print(NOMBRE_SENSOR[s]);
          Serial.print(" a los "); Serial.print(msHastaLaLinea); Serial.println(" ms. Frena.");
        }
        fase = FRENANDO; t_fase = ahora;
        break;
      }
      if (ahora - t_fase >= MS_TOPE) {
        frenar();
        if (cable()) { Serial.print("TOPE: "); Serial.print(MS_TOPE); Serial.println(" ms sin ver linea. Frena."); }
        msHastaLaLinea = 0;
        fase = FRENANDO; t_fase = ahora;
        break;
      }
      avanzarDerecho(VELOCIDAD);
      break;
    }

    case FRENANDO:
      frenar();
      if (ahora - t_fase >= MS_FRENO) {
        parar();
        fase = (msHastaLaLinea > 0) ? LLEGO : TOPE;
        t_fase = ahora;
        if (cable()) {
          float r = rumboActual();
          Serial.print("QUIETO. Rumbo al final ");
          if (r < 0 || rumboBase < 0) Serial.println("? (sin giroscopio)");
          else { Serial.print(diferencia(r, rumboBase), 1); Serial.println(" grados del de salida (+ = derecha)"); }
        }
      }
      break;

    case LLEGO:
      parar();
      digitalWrite(LED, ((ahora % 2000) < 100) ? HIGH : LOW);   // un destello cada 2 s
      break;

    case TOPE:
      parar();
      ledDestellos(ahora, 2, 300);
      break;

    case SIN_SENSORES:
      parar();
      ledDestellos(ahora, 3, 150);
      break;
  }
}

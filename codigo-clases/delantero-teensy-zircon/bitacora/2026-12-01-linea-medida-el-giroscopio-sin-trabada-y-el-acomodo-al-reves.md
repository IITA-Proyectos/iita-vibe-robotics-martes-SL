# 2026-12-01 — La línea medida, el giroscopio sin trabada y el acomodo que estaba al revés

**Quiénes:** Máximo y Juanse (mesa del delantero) + Claude (código y revisión)
**Robot:** delantero (`ROBOT2`) · Teensy `15708680`
**PC:** la computadora móvil del equipo
**Programa en el robot al cerrar:** ❓ **no lo sé.** Durante la clase se probaron versiones del partido con saque, pero
**los últimos números (avance 110, órbita 77, búsqueda 45, saque a 60°) no los vi cargados.**
🔴 **Antes de jugar: `PARTIDO-CON-SAQUE.bat`.** En el cartel: `empuja entre 45 y 65 grados`.
⚠️ **El TABLERO se estaba actualizando al cerrar** (para que sea igual al partido con saque): **se sube aparte**, cuando
esté revisado. No usarlo hasta entonces.

---

## 📋 RESUMEN DE LA CLASE

| | |
|---|---|
| ⬆️ **Lo del 24/11** | subido al empezar (commit `853cbb9`) |
| 🟩 **Línea blanca** | medida con `grabar-linea` en la cancha del aula → **{ 436, 375, 491 }** (antes 300/300/440, puestos a ojo) |
| ⏱️ **Giroscopio sin trabada** | cada medio segundo el programa quedaba **clavado 200 ms**: sacado |
| 🎯 **El acomodo al arco estaba al revés** | corregía para afuera y pateaba lejos del arco: **dado vuelta** |
| ⚽ **Patada sin retroceso** | después del golpe va directo a buscar |
| 🏎️ **Más rápido** | avance 95 → **110**, órbita 67 → **77**, búsqueda 35 → **45** |
| ⚽ **Saque** | **60°** (empuja entre 45° y 65°), golpe de **550 ms** |
| ❓ **"Dio 3 vueltas y no pateó al 0"** | sin averiguar: en la cancha van **sin cable** (es corto) y no hay monitor |

Todo esto es en el **partido con saque**, el único programa que se usa. El principal no se tocó.

---

## 1. 🟩 La línea blanca, medida

`grabar-linea` en la cancha del aula: 10 paradas (`mediciones/medicion-2026-12-01_19-02-34.txt`).

| Sensor | Verde (lo más alto) | Blanco (lo más bajo) | **Umbral nuevo** | Margen | Antes |
|---|---|---|---|---|---|
| 1 DERECHO | 133 | 740 | **436** | 303 | 300 |
| 2 IZQUIERDO | 180 | 570 | **375** | 195 | 300 |
| 3 DELANTERO | 282 | 700 | **491** | 209 | 440 |

- Con los de antes, el izquierdo y el delantero estaban **más cerca del verde que del blanco**.
- **Dudas de la medición:** el sensor 1 midió blanco **una sola vez** (y en otra parada quedó a medio camino, 578); el 3
  marcó 272 en una parada que parece medio pisando la línea (en las demás 90-160); el 2 marcó solo 570 en un blanco (en
  los otros 760). Igual los márgenes quedan grandes.

## 2. ⏱️ El giroscopio ya no clava el programa

**Lo que pasaba (desde siempre):** cada medio segundo el programa le preguntaba al giroscopio "¿seguís andando?" con una
función de la librería que **espera 200 ms adentro**. En ese rato el robot **no miraba la línea ni la cámara** y los
motores seguían con la última orden. Pasaba justo **rodeando la pelota, en el saque y en la patada** (es lo de "los 200 ms
clavados" del 13/10).

**Ahora** lee el mismo dato directo del chip (el registro `0x39`), como ya hacía el arranque desde el 09/11: **no espera
nada**. La corrección de la patada (KD) no cambia con un programa más rápido: está hecha con tiempo.

**Qué debería mejorar (sin probar todavía):** el saque y la órbita se pasan menos, la patada sale más derecha, la línea se
mira siempre.

## 3. 🎯 El acomodo al arco estaba al revés

**Lo que vio el equipo:** "corrige de a pulsitos para el lado que no es, apunta afuera y no al arco, y ahí patea mal".

**Por qué:** al rodear la pelota hacia un lado, **el frente gira para el otro lado**. Con el arco a la izquierda hay que
rodear hacia la **derecha** (así el frente gira a la izquierda y el arco queda detrás de la pelota). Estaba programado al
revés. **Arreglado.**

**Lo mismo, sin tocar todavía:** cuando llega a la pelota y elige **para qué lado empezar a rodear**, si ve el arco usa la
misma cuenta al revés (si no lo ve usa el rumbo cero, que está bien). Puede hacerlo empezar por el camino largo.
**Quedó preguntado** si se da vuelta también.

## 4. ⚽ La patada y el saque

- **Patada sin retroceso** (`MS_RETROCESO` 700 → **0**): al terminar el golpe va directo a buscar. Si se quiere de vuelta,
  700. **El saque sigue retrocediendo** (155 × 300): quedó preguntado si también se saca.
- **Saque:** `GRADOS_SAQUE` 45 → 45,5 → **60**. Con la ventana (15 antes, 5 después) empuja **entre 45° y 65°**, casi
  siempre apenas pasa los 45°. `MS_SAQUE` 600 → **550**.

## 5. 🏎️ Más rápido

| | antes | ahora |
|---|---|---|
| `VEL_AVANCE` (yendo a la pelota de lejos) | 95 | 100 → **110** |
| `VEL_ORB_TRASERA` (la órbita normal) | 67 | **77** |
| `VEL_GIRO_CONTINUO` (girando en BUSCANDO) | 35 | **45** (el número lo propuse yo; en la Roboliga 50 chocaba la pelota) |

## 6. ❓ "Dio como 3 vueltas y no pateó al 0"

No se pudo averiguar: **en la cancha van sin cable** (es muy corto) y no hay monitor. Las dos causas posibles:
1. **La pelota queda entre 10° y 18°** al pasar por el rumbo cero: para patear al cero pide menos de 10°, pero rodeando
   solo la endereza si pasa de 18°. Es un pendiente que ya estaba.
2. **Que el robot crea que el giroscopio no anda** (sin giroscopio no patea al cero). Hoy cambió la forma de preguntarle
   (punto 2). **Cómo distinguirlo sin cable:** si a los ~10 s deja de rodear y se pone a buscar, es esta.


### ✅ AVERIGUADO el 08/12: la causa 1 es un hueco entre dos constantes

Revisando los tres numeros juntos en `partido-con-saque`:

```
para PATEAR al cero, la pelota tiene que estar a menos de   10   (TOL_ANG_LEJOS_PELOTA)
pero rodeando, solo la recentra si se pasa de               18   (TOL_ANG_ORB_ENTRA)
y cuando la recentra, la deja en                             9   (TOL_ANG_ORB_SALE)
```

**Entre 10 y 18 grados el robot no hace ninguna de las dos cosas:** no corrige la pelota (no llego
a 18) y no puede patear (no bajo de 10). Rodea para siempre. Y el `SALE = 9` la deja al borde de
los 10, asi que cualquier cosa la devuelve al hueco.

**Lo abrio el cambio del 17/11:** ese dia se apreto la tolerancia de la patada de 12 a 10 y **no se
toco el 18 de la orbita**. Antes el hueco era 12-18; quedo 10-18, mas ancho.

**LA REGLA QUE FALTABA ESCRITA:** la banda que la orbita **tolera** tiene que caber dentro de la
banda que la patada **exige**. Si la orbita permite mas desvio del que la patada acepta, queda un
hueco donde el robot no corrige ni patea.

**Arreglo propuesto, SIN HACER** (pendiente de decidir con el equipo):

| constante | hoy | propuesto |
|---|---|---|
| `TOL_ANG_ORB_ENTRA` | 18 | **8** |
| `TOL_ANG_ORB_SALE` | 9 | **4** |
| `TOL_ANG_LEJOS_PELOTA` | 10 | 10 (queda) |

**El costo:** recentrar mas seguido hace la orbita mas lenta, justo lo contrario de lo que se
buscaba el 17/11. Pero una orbita un poco mas lenta que SI patea le gana a una rapida que da tres
vueltas y no patea nunca.

La causa 2 (que crea que el giroscopio no anda) sigue con el discriminador de arriba: **si a los
~10 s deja de rodear y se pone a buscar, es esa.**
---

## ⚠️ Qué queda por VER

1. 🔴 **Las 3 vueltas sin patear al 0:** ¿a los ~10 s se pone a buscar, o sigue rodeando?
2. 🔴 **El acomodo al arco dado vuelta:** que los pulsitos giren el frente **hacia** el arco.
3. **Con el giroscopio sin trabada:** que la patada salga más derecha y el saque no se pase.
4. **Avance 110, órbita 77, búsqueda 45:** que no choque la pelota ni la pierda.
5. **La línea nueva:** que frene en el blanco en toda la cancha.

## 🔧 Qué queda por HACER

1. 🔴 **Antes de jugar: `PARTIDO-CON-SAQUE.bat`.**
2. **Subir el TABLERO** cuando esté revisado (se estaba igualando al partido con saque, con la órbita en 77 y la búsqueda
   en 45).
3. Contestar las dos preguntas: el lado para empezar a rodear viendo el arco, y el retroceso del saque.
4. Pendiente de antes: enderezar la pelota al pasar por el cero con 10°-18°.

---

## Nota de método

**Lo que salió bien:** la medición de la línea reemplazó números puestos a ojo, y la observación del equipo ("corrige para
el lado que no es") encontró un error que en el código parecía razonable: mirando la cancha se ve lo que leyendo no.
**Lo que falta:** sin cable no hay monitor en la cancha. Para saber qué pasa en las pruebas hay que mirar con atención qué
hace el robot y contarlo en una frase (por ejemplo, "a los 10 s se puso a buscar").

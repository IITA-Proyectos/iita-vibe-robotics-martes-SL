# 2026-11-24 (martes): todo a 40, el despeje a 220 y la barrida que no se corta

**Quiénes:** Diego y Laureano (cancha, pruebas y pedidos) + Claude (código, revisión y carga)
**Robot:** el **ARQUERO**, Teensy con número de serie `13348550`
**Modificados:**
- `funciona/partido-0921`: la 0921k con la barrida del 17/11 y los números de hoy.
- `pruebas/tablero`: MOVIMIENTOS 6, y que acepte los renglones de Windows.
- El `README.md`.

**Nuevo:** `pruebas/rapido-derecho` (del 13/11, sin subir hasta hoy).

**No se subió:**
- `pruebas/tablero/copias-partido/` y `canchas/`, que son copias locales;
- las carpetas `__pycache__`;
- el script de la cámara (umbral naranja 79 → 78, solo en esta PC).

---

## 🎯 EL RESUMEN

**1. Se juntó el trabajo de las dos compus** (§2). El 17/11 la otra compu subió la barrida de corrido hasta ±90°. Esta tenía, sin subir, lo del 13/11. El equipo eligió **la barrida del 17/11** y **el despeje rápido del 13/11**.

**2. Todos los giros sobre el eje pasaron a 40** (§3): la barrida y los dos enderezados. El equipo: *"funciona mucho mejor en general. Cuando debe retroceder después del despeje se acomoda más suave y hace que el retroceso sea MUCHÍSIMO más prolijo"*.

**3. La barrida se cortaba al ver la pelota, y se arregló** (§4). Era la misma inercia del 17/11, pero en otro lugar.

**4. El despeje y el seguimiento, más rápidos** (§5): despeje a 220, vuelta a 100, 15 por cm de costado. *"Funciona mejor."*

**5. Cuatro números del giroscopio y la rampa** que pegó el equipo (§6). *"Funciona bien."*

**6. En el tablero, MOVIMIENTOS 6 hace el despeje de hoy** (§7). La pestaña PARTIDO **no está adaptada**.

**Lo que quedó en el robot:** la 0921k con sello `20261124-211316`.

---

## 1. Lo que pasó el 13/11 después de la bitácora anterior (y no se había anotado)

Ese día siguió en una cancha **de otro material**:

- **El despeje subió a 200 durante 533 ms** (era 160 / 666): *"el despeje lo hace algo lento"*. Se probó y anduvo. Es el que se usa hoy, más subido (§5).
- **Una barrida de ida y vuelta hasta ±60°**, frenando y mirando cada 20°. Anduvo, pero el 17/11 la otra compu hizo otra. Hoy se eligió la del 17/11 y esta quedó descartada (hay copia local).
- **"El tablero no funciona":** el robot daba un tironcito y se cortaba. Era la **batería apagada**: con el USB solo, los motores reciben muy poco. Para probar con el tablero, **batería prendida**.
- **Varias cargas cortadas a la mitad** ("Error writing to Teensy"), casi siempre al pasar del programa del tablero al de partido. El Teensy quedaba en MODO CARGA, sin programa, y se grabó directo.
- **El cable USB hace falso contacto:** el robot aparecía y desaparecía.
- **El sensor de adelante marcaba 760 en el verde**, que es lo que marca sobre blanco. A la estrategia 1 no le afecta, porque no lo usa. A la 2 y a la técnica challenge sí. **Sin revisar.**
- **El robot "se quedaba quieto" después de cargar:** había arrancado con el USB, sin fuerza en las ruedas, y no vuelve a empezar al prender la batería. Para jugar: **desenchufar el USB, apoyarlo y recién ahí prender la batería.**
- **`pruebas/rapido-derecho`**, pedido: *"un programa que el robot vaya a una velocidad rápida, que sea simple"*. Va derecho a 200 hasta una línea blanca, o 2,5 s. Se cargó una vez; nunca se probó en cancha.

---

## 2. Juntar las dos compus

Al empezar, `git fetch` trajo el commit `056e6f3` del 17/11 (otra compu): la barrida de corrido hasta ±90° y `pruebas/velocidad-giro`. Esta compu tenía, **sin subir**, lo del 13/11. Las dos cambiaban el programa de partido.

El equipo eligió **"la del 17/11: de corrido ±90°"** y **"200 durante 533 ms"**. Se guardó una copia de lo local, se trajo lo de GitHub y al despeje se le puso 200 / 533.

> **Lección:** siempre `git fetch` al empezar, y subir al terminar. Si no, se pierde o se pisa trabajo.

---

## 3. Todos los giros sobre el eje a 40

El 17/11 se midió que **girar con las tres ruedas arranca con 35** (no 70).

| Pedido | Qué cambió |
|---|---|
| *"va bastante rápido y no llega a detectar la pelota"*, y eligieron 40 | `PWM_BARRIDA_TRES` 80 → **40**. *"Funciona bien la velocidad"* |
| *"que en todos los giros sobre el eje, ya sea para acomodarse, sean de 40"* | Enderezarse (`PWM_MIN/MAX_ACOMODO`) 75/85 → **40**, tope 3 → 5 s. Enderezarse antes de volver del despeje (`PWM_MIN/MAX_GIRO`) 70/85 → **40**, tope 1,5 → 3 s |

**El resultado:** *"MUCHÍSIMO más prolijo"*. A 85 se pasaba al enderezarse y volvía torcido. A 40 casi no se pasa.

---

## 4. La barrida que se cortaba al ver la pelota

**Lo que vieron:** *"detecta la pelota, se endereza pero de ahí se queda quieto"*. A los segundos volvía a barrer, con la pelota **al costado**.

**La causa:** al ver la pelota mientras giraba, frenaba y **enseguida** giraba para el otro lado, para volver a 0°. Por la inercia, y porque el giroscopio llega un poco tarde, el rumbo seguía marcando el giro viejo. El programa lo leía como "giró al revés" (`GIRO_AL_REVES`) y **cortaba la barrida**: se enderezaba, quedaba quieto 4 s y volvía a barrer.

Es **el mismo problema que el 17/11 se arregló en las puntas**, con el freno de 0,25 s, pero ahí no se había puesto al ver la pelota.

**El arreglo:** una fase nueva, `BARRIDA_FRENO_VIO`. Al verla, frena `MS_FRENO_INVERTIR_BARRIDA` (250 ms) y recién después vuelve a 0°.

Además, pedido del equipo (*"que se vaya hacia el lado que está la pelota para que la tenga enfrente"*): **de costado hasta 3 s** (`MS_TOPE_COSTADO_BARRIDA` 1500 → 3000). Si no la encuentra, vuelve a donde estaba.

**Lo que NO se cambió:** se pidió sacar las esperas de 4 s de la barrida y después *"no, no, solo cargá el programa"*. Quedaron como estaban.

---

## 5. Más rápido

| Pedido | Qué cambió |
|---|---|
| *"le vuelta del despeje ponela a 100"* | `potenciaVueltaDespeje` 80 → **100** |
| *"en la barrida en la velocidad de ir de costado subila a 150"*, y después *"ponele 100"* | `VEL_COSTADO_BARRIDA` 100 → 150 → **100** |
| *"en las rampas de cada motor pone 10 cada 20 ms"*, y después *"ponele 10 cada 15"* | `MS_RAMPA_RUEDA` 10 → 20 → **15**: el despeje llega a 220 en 0,33 s |
| *"que la velocidad por cada cm sea de 15"* | `kpLateral` 11,5 → **15**: de costado llega al máximo (160) con la pelota a 11 cm |
| *"a la velocidad de despeje subila a 220"* | `potenciaDespeje` 200 → **220** |

*"Ya lo probamos y funciona mejor."*

---

## 6. Los cuatro números que pegó el equipo

| Número | Antes | Ahora | Qué es |
|---|---|---|---|
| `LADO_TRASERA` | 89 | **80** | cuánto empuja la rueda de atrás al ir de costado |
| `KP_RUMBO` | 5 | **2,5** | corrección del giroscopio por grado torcido |
| `KI_RUMBO` | 1,5 | **0** | la corrección "si sigue torcido un rato" (apagada) |
| `RAMPA_MOV_PASO` | 10 | **17** | la rampa general (de 0 a 160 en ~0,1 s) |

Se explicó qué hace cada uno antes de cambiarlo. El equipo dijo *"sí, los 4"*, y después *"funciona bien"*.

⚠️ `MS_MEDIO_AL_MEDIO` (2228 ms) se midió con `LADO_TRASERA` 89.

---

## 7. El tablero

- **MOVIMIENTOS 6 = el despeje de hoy:** pedido *"actualizá el tablero a este despeje"*, y eligieron *"solo MOVIMIENTOS 6"*. Copia el del partido: 220 con la rampa de cada motor, espera de plano, enderezarse a 40, vuelta a 100 hasta la línea, enderezarse y empujoncito.
  - Cualquier tecla lo frena. El tope del 6 subió a 35 s.
  - El 9 y el 10 siguen con el despeje viejo.
  - Revisado por agentes; compila. Se cargó el tablero, pero **el 6 no se probó con el robot**.
- **Los renglones de Windows (CRLF):** con `core.autocrlf=true`, git deja los archivos en CRLF. El tablero ahora lee y guarda igual con LF o con CRLF.
- **La pestaña PARTIDO NO está adaptada** (*"el tablero lo dejamos para después"*):
  - no acepta la barrida de ±90°, 1 cuadro, los giros a 40 ni la vuelta a 100, así que **no deja guardar**;
  - sus textos todavía hablan de una barrida "de ida y vuelta" del 13/11 que ya no existe;
  - su autoprueba falla en "el programa de partido";
  - MOVIMIENTOS 6 tiene la corrección de rumbo y la rampa de antes del §6.
- **Mientras tanto,** los números del partido se cambiaron con las funciones de guardar del tablero: copia en `copias-partido`, sello nuevo y una línea en `registro.txt` cada vez.

---

## 8. La cámara

Se cargó `pruebas/ver-camara` para ver qué manda la cámara, y dijo **"no llega NADA por Serial1"**, incluso con la batería prendida. Pero con el programa de partido el robot sí detectaba la pelota en la barrida.

**Sin resolver.** Puede ser:
- que la cámara tarde en arrancar;
- el cable de los pines 0 y 1;
- el falso contacto del USB, que cortó la lectura una vez.

---

## 9. Lo que se cargó

Muchas cargas: un sello nuevo por cada cambio, más el tablero y ver-camara.
- **Lo último:** la 0921k con sello **`20261124-211316`**. Se grabó directo, porque venía del tablero y la carga normal se cortó.
- **Comprobado:** en cada carga el robot contestó su `#PARTIDO` con el sello, o se miró que el programa compilado tuviera el sello nuevo.

---

## 10. Errores (míos)

1. **Al leer el pedido de la barrida que "no tiene que parar"** propuse sacar tres paradas, y era solo una. El equipo lo corrigió.
2. **El 13/11 no subí nada a GitHub,** y el 17/11 la otra compu trabajó sobre lo viejo. Hoy hubo que elegir entre dos barridas.
3. **Dejé pasar el freno al ver la pelota:** el 17/11 se arregló la inercia en las puntas, pero no en ese lugar. Se encontró cuando el equipo describió el síntoma.

---

## 11. Qué queda pendiente

### 🔴 El programa de juego
- 🔴 **Probar en un partido** todo junto: la barrida a 40 con el freno al verla, el despeje a 220 y los 4 números.
- ⬜ Volver a medir `MS_MEDIO_AL_MEDIO` (CANCHA 2), porque `LADO_TRASERA` cambió.
- ⬜ Si con la pelota quieta a 30-60 cm igual vuelve a barrer, la cámara la está perdiendo.

### 🔴 La cámara
- 🔴 Ver por qué `ver-camara` dice "no llega NADA": LEDs de la cámara, cables 0 y 1, script.

### ⬜ El tablero
- ⬜ Adaptar la pestaña PARTIDO a la barrida de ±90° y a los números de hoy, y que su autoprueba vuelva a dar OK.
- ⬜ Copiarle a MOVIMIENTOS 6 los 4 números del §6.

### ⬜ El robot
- ⬜ **Cambiar el cable USB**, que hace falso contacto.
- ⬜ Revisar el **sensor de adelante** (760 en el verde).

### ⬜ Arrastres
- ⬜ La estrategia 2: los 3 problemas de la revisión del 09/11.
- ⬜ El script de la cámara con el umbral 79 → 78, solo en esta PC.
- ⬜ Anotar los resultados de la Roboliga del 11/11: en los respaldos del delantero hay un archivo que se llama "tercer puesto".

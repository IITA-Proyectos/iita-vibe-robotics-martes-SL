# 2026-12-08 (martes): la diagonal del despeje y PROBAR-DIAGONAL

**Quiénes:** Diego y Laureano (cancha, pruebas e ideas) + Claude (código y carga)
**Robot:** el **ARQUERO**, Teensy `13348550`
**Modificados:**
- `funciona/partido-0921`: la 0921k, sello final `20261208-203410`.
- `pruebas/tablero`: MOVIMIENTOS 6.

**Nuevo:** `pruebas/probar-diagonal`.

---

## 🎯 EL RESUMEN

1. **El despeje sale antes y llega más cerca:** sale con la pelota a **25 cm** y la ida llega a unos **35 cm**.
2. **La ida tiene su propia rampa** (10 cada 15 ms). Lo demás no cambió.
3. **La idea del equipo, la anticipación:** al despejar, la ida va **en diagonal** hacia donde el robot se venía moviendo. **Sin probar bien.**
4. **`pruebas/probar-diagonal`:** hace la ida del despeje en diagonal con teclas, dice cuánto se torció, y deja ajustar cada rueda.
5. **El robot quedó con PROBAR-DIAGONAL cargado.** 🚨 **Antes de jugar hay que cargar el partido.**

---

## 1. El despeje, número por número

| Pedido | Qué cambió |
|---|---|
| *"¿a cuántos cm despeja?"*, y después *"bajale el 30 a 15 y la ida a 25"* | `umbralCm` 30 → 15; `msAdelante` 533 → 350 |
| *"subile a la ida a 38 cm"* | `msAdelante` → 445 |
| *"solo en la ida del despeje 10 cada 5 ms, lo demás lento como está, que lo hace bien, y que sea 35 cm"* | Una **rampa nueva solo para la ida**, `MS_RAMPA_RUEDA_IDA` (5), con su función `aplicarSuaveCon`; `msAdelante` → 315 |
| *"bajale a 10 cada 10 ms, que despeje a 20 cm"* | `MS_RAMPA_RUEDA_IDA` → 10; `umbralCm` → 20; `msAdelante` → 370 (~35 cm) |
| *"cargá el programa con el despeje en diagonal y hacé la rampa más lenta"* | `MS_RAMPA_RUEDA_IDA` → **15**; `msAdelante` → **425** (~35 cm) |
| *"reacciona peor que el programa del primer partido"*, y después *"ponelo a 25"* | `umbralCm` → **25** (§3) |

⚠️ Los cm de la ida son **una cuenta**: con el sello del 21/09, 160 durante 666 ms daba unos 50 cm. **No se midieron con regla.**

---

## 2. La anticipación: la idea del equipo

**El problema que vieron:** *"cuando despeja, va derecho recto y la pelota es la que se pasa de largo cuando viene en diagonal"*.

**La idea:** *"que el robot, en vez de usar la cámara porque andaba más o menos, use el movimiento del motor [...] para despejar en diagonal e interceptar la pelota"*.

**Cómo quedó** (`anticiparEnElDespeje`):
1. Mientras sigue la pelota de costado, lleva un **promedio** de para qué lado y con cuánta fuerza se venía moviendo, más o menos el último medio segundo (`anotarLateral`, `lateralPromedio`).
2. Al salir a despejar, le **suma esa diagonal a la ida** (`lateralAnticipado`).
3. Si estaba quieto, sale derecho como antes.

**Primera prueba:** *"nunca llega a ir en diagonal"*. Era muy chiquita: la mitad de la fuerza, y encima subía con la rampa. Se pasó al doble: `FACTOR_ANTICIPAR` 0,5 → **1,0** y `PWM_MAX_ANTICIPAR` 80 → **150**. **Así no se probó todavía.**

---

## 3. "Reacciona más lento que el programa del primer partido"

Comparado con el del 21/09 (`respaldos/partido-2026-09-21`):

| Qué | 21/09 | Hoy |
|---|---|---|
| Sale a despejar con la pelota a | 30 cm | 20 cm, y después **25** |
| Adelantarse a la pelota (predicción) | sí | no (se sacó el 03/11, oscilaba) |
| Arranque de la ida | a 200 en 0,2 s | a 220 en 0,33 s |
| Antes de volver | volvía enseguida | espera a quedar plano y se endereza a 40 |
| Barrida | no tenía | a los 2,5 s sin pelota |
| Seguir de costado | 11,5 por cm, tope 120 | 15 por cm, tope 160 (hoy más rápido) |

---

## 4. MOVIMIENTOS 6 en el tablero: la ida se tuerce a la izquierda

- **Al principio de la clase:** se le copió al 6 el despeje de ese momento (370 ms, rampa de la ida 10 cada 10 ms).
- **Las 4 pruebas del 6:** en todas, la ida **se tuerce a la izquierda, entre 13 y 18°**, con el máximo al final de la ida. Esas pruebas se hicieron con estos números del tablero: `KP_RUMBO` 6, `KI_RUMBO` 1,25, `MAX_CORRECCION_RUMBO` 75 y `msFreno` 150. En una, además, la vuelta zigzagueó.
- **Por qué, más o menos:** la corrección del giroscopio llega tarde (promedio 7 a 10, pocas veces al tope). Además pasa por la rampa de cada motor.
- ⚠️ **El partido tiene `KP_RUMBO` 2,5 y `KI_RUMBO` 0**, que corrigen todavía menos.
- **Pedido y no hecho:** que en el 6 se puedan probar la **rampa de la ida** y una **corrección fija hacia la derecha** durante la ida, con una explicación simple.
- 🚨 **El 6 quedó desactualizado:** tiene 370 ms y rampa de la ida 10; el partido, 425 y 15.

---

## 5. Herramientas nuevas

- **`pruebas/probar-ruedas`** (del 12/10) se cargó para probar los motores uno por uno: *"ni llega a moverse"*. Arranca a 90, y casi seguro la batería estaba apagada.
- **`pruebas/probar-diagonal`** (nuevo). Pedido: *"un programa para probar los movimientos en diagonal con el robot mirando al frente, porque no lo hace bien"*, y después *"otra herramienta que pueda ajustar la velocidad individual de cada motor"*.
  - Hace la ida del despeje con la misma mezcla de ruedas del partido.
  - Teclas por `mirar.bat`:
    - **q / e / w** diagonal izquierda / diagonal derecha / derecho;
    - **< >** costado; **+ −** avance; **t T** duración; **m M** rampa;
    - **r R** `LADO_TRASERA`; **f F** `LADO_FRENTE`;
    - **i I / d D / a A** cada rueda en %;
    - **g** giroscopio.
  - Al final dice cuánto se torció.

**Los valores del equipo para "una diagonal muy diagonal":** avance 220, costado 170, duración 625 ms, `LADO_FRENTE` 74, `LADO_TRASERA` 86, ruedas al 100%, con giroscopio.

| Prueba | Lo más torcido | Al final |
|---|---|---|
| diagonal a la izquierda | 20° a la izquierda | 29° a la izquierda |
| diagonal a la derecha | 17° a la derecha | 8° a la derecha |

**Se tuerce para el mismo lado al que va:** es la proporción entre las ruedas de adelante y la de atrás al ir de costado (`LADO_FRENTE` / `LADO_TRASERA`), no una rueda más fuerte. Hay que seguir probando.

---

## 6. Qué queda pendiente

- 🔴 **LA PRÓXIMA CLASE, pedido del equipo:** *"cuando el robot ve que la pelota está a un rango de 55 cm y está quieta, que despeje; eso tiene que ser permanente"*.
- 🔴 **Cargar el partido:** el robot tiene PROBAR-DIAGONAL.
- 🔴 **Probar la anticipación al doble** en la cancha.
- 🔴 **La diagonal se tuerce hacia el lado al que va.** Seguir con PROBAR-DIAGONAL (`LADO_FRENTE` / `LADO_TRASERA`) y pasar al partido lo que quede bien.
- ⬜ **La ida se tuerce ~17° a la izquierda:** probar en el tablero la rampa de la ida y una corrección fija, como se pidió. Y poner el 6 igual al partido (425 ms, rampa 15).
- ⬜ **Arrastres:**
  - el cable USB con falso contacto;
  - la cámara (`ver-camara`: "no llega NADA");
  - la pestaña PARTIDO del tablero sin adaptar;
  - el sensor de adelante.

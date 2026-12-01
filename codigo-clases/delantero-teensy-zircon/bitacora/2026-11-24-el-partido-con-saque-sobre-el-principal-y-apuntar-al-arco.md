# 2026-11-24 — El partido con saque sobre el principal, apuntar al arco y la cámara más oscura

**Quiénes:** Máximo y Juanse (mesa del delantero) + Claude (código y revisión; revisores automáticos para los cambios grandes)
**Robot:** delantero (`ROBOT2`) · Teensy `15708680`
**PC:** la computadora móvil del equipo
**Programa en el robot al cerrar:** ❓ **no lo sé.** Durante la clase se probaron versiones del partido con saque, pero
**los últimos cambios (acomodarse al arco, saque a 45° con ventana de 30 a 50, espera de 400 ms) no los vi cargados.**
🔴 **Antes de jugar: `PARTIDO-CON-SAQUE.bat`, y en el cartel tiene que decir `empuja entre 30 y 50 grados`.**

---

## 📋 RESUMEN DE LA CLASE

| | |
|---|---|
| 🏆 **La Roboliga** | **tercer puesto** (4-5, 3-7 y 10-0), según el commit del 17/11 |
| 🔀 **Un solo programa** | de ahora en más **solo se usa `PARTIDO-CON-SAQUE.bat`**. El principal (`CARGAR-ROBOT.bat`) queda de referencia, sin tocar |
| 🧩 **El partido con saque, rehecho** | = el **principal del 17/11** (patear rápido, umbrales de la clase 300/300/440) **+ el saque** |
| 🛑 **El freno antes de patear al cero** | no frenaba de verdad: **arreglado** (solo en el partido con saque) |
| 🎯 **Apuntar al arco** | apenas ve el arco, **se acomoda al arco** y no al rumbo 0. Si en 2 s no se alinea, patea donde mira |
| ⚽ **El saque** | 45°, empuja **entre 30° y 50°**, 230 × **600 ms**, la vuelta **más lenta** (golpe 120 × 160 ms, después 55) |
| ⏱️ **Se paraba 2 s** | al perder la pelota rodeándola la esperaba 1 s: ahora **400 ms** |
| 📷 **La cámara** | imagen **más oscura** (`OSCURECER = 0.7`): **probado, anda bien** |
| ❓ **Sin probar** | todo lo del partido con saque de la segunda mitad de la clase |

---

## 1. 🔄 Lo que estaba en GitHub y lo que estaba solo en esta compu

- **Del 17/11, hecho en otra compu, se trajo:** el principal **"patear rápido"** (ya no da la vuelta antes de patear al
  cero; tolerancias 10 / 8 / 8; freno antes de patear al cero; el arco manda 2 s), la prueba `rumbo-vivo` y el respaldo
  `respaldos/delantero-2026-11-11-ROBOLIGA-2026-tercer-puesto.ino`.
- **El principal quedó con los umbrales de la clase 300 / 300 / 440** (pedido del equipo). Los de la Roboliga
  (437 / 443 / 447) quedaron en la bitácora y en la medición del 13/11.
- **Lo de la Roboliga, que estaba solo en esta compu, se subió** (commit `671e015`): el partido con saque como terminó,
  el Tactical de áreas, la medición de la línea y la bitácora del 13/11, **corregida arriba** (se había escrito antes de los
  últimos cambios del día).
- ❓ **No está claro con qué programa jugó cada partido.** El respaldo del 17/11 es el **principal**; lo último que se vio
  cargado en la competencia fue el **partido con saque**. Ese quedó guardado aparte:
  `respaldos/partido-con-saque-2026-11-13-ROBOLIGA-el-ultimo-cargado.ino`.

## 2. 🧩 El partido con saque, rehecho sobre el principal

**El pedido:** que `PARTIDO-CON-SAQUE.bat` tenga **el principal de hoy más el saque**. La copia vieja tenía el saque, pero
no lo del 17/11, y tenía los umbrales de la Roboliga.

**Cómo se hizo:** un ayudante juntó los dos programas (desde el punto donde se separaron, el 09/11) y tres revisores lo
leyeron por separado: que en el juego normal sea igual al principal, que el saque sea el mismo, y que la mezcla no tenga
errores. Se comparó número por número: **todos los ajustes del juego normal son los del principal.**

**Lo que cambió respecto de la copia de la Roboliga:**
- **El freno de 200 ms antes de la patada al arco** (`MS_FRENO_PATADA`) quedó en **0**, como el principal.
- **Se sacó** el "aprendizaje del lado de la órbita": elige el lado como el principal (hacia el arco si lo ve, si no hacia
  el cero).
- **Arranca rápido:** apenas la cámara manda datos, sin la cuenta de 2 s (eso es del saque, se quedó).

## 3. 🛑 El freno antes de patear al cero no frenaba

Lo encontraron los revisores, y **estaba también en el principal del 17/11**. Mientras "frenaba" 300 ms, el programa
seguía de largo a la parte que vuelve a orbitar, y la órbita le pisaba el freno: el robot **seguía rodeando** y empujando de
costado. **Arreglado solo en el partido con saque** (pedido del equipo). El freno quedó en **200 ms**. **El principal
sigue con el error.**

## 4. 🎯 Apuntar al arco, no al rumbo cero

**Lo que vio el equipo:** "dio 2 vueltas y veía el arco", y después: "se acomoda al 0 y no al arco amarillo".

**Por qué pasaba:** el rumbo cero es hacia donde mira al prenderlo, o sea hacia el arco rival. Al pasar por el cero **veía
el arco**, y desde el 17/11, viendo el arco, no pateaba al cero durante 2 s (`MS_PRIORIDAD_ARCO`) — pero **no se frenaba**,
seguía rodeando, se pasaba, y daba la vuelta otra vez.

**Cómo quedó (pedido del equipo: "que trate de alinearse al arco, sino al rumbo 0"):**
1. **Apenas ve el arco**, frena 200 ms y mira bien.
2. **Se acomoda al arco:** rodea la pelota a pulsitos (40 ms) hacia el lado del arco. Lejos de alinearse (más de 15°),
   pulsitos seguidos (pausa 30 ms); cerca, espaciados (pausa 120 ms, la cámara mira quieta). Si la pelota se le tuerce, la
   endereza girando en el lugar.
3. **Si se alinea → patea al arco.**
4. **Si en 2 s no se alinea → patea donde mira** (ya mira para el lado del arco), con la pelota derecha. Elegido por el
   equipo.
5. **Si un rival le tapa el arco**, lo espera quieto hasta ~0,9 s sin perder la cuenta. Si lo pierde más que eso, sigue
   rodeando normal y usa el rumbo cero.
6. **Si nunca ve el arco**, el rumbo cero, como antes. `MS_PRIORIDAD_ARCO` quedó en 0.

**Revisado tres veces.** Se arreglaron: la pelota entre 10° y 18° que no dejaba patear a nada, los pulsitos que duraban
240 ms por la espera del giroscopio (ahora no le pregunta al giroscopio mientras se acomoda), patear con el envión de un
pulsito, cortar al primer hueco cuando tapan el arco, y la rueda que seguía empujando al dejar de acomodarse.

**Queda, de antes:** en la órbita normal, si pasa por el cero con la pelota torcida entre 10° y 18°, no patea y sigue.

## 5. ⚽ El saque

**Lo que vio el equipo:** "el saque lo hace recto" y "la órbita se pasa de la pelota". **No quedó dicho por qué salió
recto** (el equipo dijo que lo iba a explicar).

| | Roboliga | ahora |
|---|---|---|
| Ángulo (`GRADOS_SAQUE`) | 45° | 60 → 55 → **45°** |
| Cuándo empuja | a ±8° del ángulo | **entre 30° y 50°** (`TOL_SAQUE_ANTES` 15, `TOL_SAQUE_DESPUES` 5) |
| Empuje | 230 × 900 ms | 230 × **600 ms** |
| Golpe para arrancar la vuelta | 120 × 300 (el de la órbita normal) | **120 × 160 ms**, propio del saque |
| La vuelta | 67 (la de la órbita normal) | **55**, propia del saque |
| Freno antes de empujar | 200 ms | 200 ms |
| Sorteo y defensa | 20 % centro, 40 % izq, 40 % der | igual |

- **Ojo con la ventana:** como arranca mirando al arco (0°) y gira hacia 45°, **casi siempre va a empujar apenas pase los
  30°**. Para que empuje más cerca de 45°, bajar `TOL_SAQUE_ANTES`.
- **Ojo con el 55:** si se planta y no se mueve, se queda quieto hasta **8 s** (`MS_SAQUE_MAX`) y después juega normal.

## 6. ⏱️ Se paraba 2 segundos

**Lo que vio el equipo:** "a veces se para 2 s después de escapar de la línea o de un giro", **sin zumbar**, y después
**se pone a buscar**. Era la espera al **perder la pelota rodeándola**: frenaba y la esperaba 1 s (`MS_AGUANTE_ORBITA`),
más 0,3 s de gracia. **Bajó a 400 ms** (pedido del equipo). Si sale a buscar con la pelota ahí nomás, subir a 600.

## 7. 📷 La cámara más oscura

- **Lo que tenía la cámara al empezar:** el programa de la Roboliga, con amarillo `(20, 45, -10, 5, 20, 50)` y
  `HORIZONTE = 0`. Con la luz del aula ese amarillo no ve el arco (en el aula el arco mide L 92-98).
- **El equipo puso** amarillo `(70, 97, -10, 5, 20, 60)` y `HORIZONTE = 20`.
- **Imagen más oscura (pedido del equipo):** después de los 2 s del arranque, la cámara **congela** la ganancia y la
  exposición en el **70 %** de lo que eligió sola (`OSCURECER = 0.7`). Así el brillo de la pelota y el arco no se queman.
  **Lo probaron y anda bien.** Se pasó por el chat; el equipo lo pegó en el IDE.
- **Copias:** `copias-de-seguridad-camara/1124.py` (antes de oscurecer) y `1124oscura.py` (con `OSCURECER`).
  `1109conhorizonte.py`, que es el que usa el equipo, quedó igual a `1124oscura.py`.
- ⚠️ **Prenderla mirando la cancha:** lo que ve al prenderse queda fijo.

---

## 🔢 Todos los números que cambiaron en el partido con saque (Roboliga → hoy)

| | Roboliga | hoy | por qué |
|---|---|---|---|
| `UMBRAL_LINEA` | 437/443/447 | **300/300/440** | los de la clase |
| `VUELTAS_PARA_RUMBO0` | 1 | **0** | patear rápido (17/11) |
| `TOL_ANG_LEJOS_PELOTA` / `_ARCO` / `TOL_ANG_ALINEADO` / `TOL_RUMBO` | 12 / 12 / 10 / 12 | **10 / 8 / 8 / 8** | las del principal |
| Patada | 190 × 500, trim 6, KP 5, KD 0,3 | 190 × **450**, trim **5**, KP **6**, KD **0,6** | la del principal |
| Retroceso | 100 × 400 | **110 × 700** | el del principal |
| `XP_FRENAR` | 90 | **70** | el del principal |
| `VEL_ESCAPE_FUERTE` | 155 | **135** | el del principal |
| `MS_FRENO_PATADA` | 200 | **0** | como el principal |
| `MS_FRENO_PRE_PATADA` | — | **200** | freno antes de patear al cero (arreglado) |
| `MS_PRIORIDAD_ARCO` | — | **0** | lo reemplaza acomodarse al arco |
| Acomodarse al arco | — | 2000 ms, pulsitos 40 ms a 120, pausa 30/120, fino desde 15°, extra 500, sin arco 600, pausa 1000 | nuevo |
| `MS_AGUANTE_ORBITA` | 1000 | **400** | se paraba 2 s |
| Saque | ver el punto 5 | | |

---

## ⚠️ Qué queda por VER

1. 🔴 **Acomodarse al arco:** que se alinee y patee al arco; si no, que patee a los 2 s y **no dé vueltas**. Si es muy
   lento, bajar `MS_ESPERA_ACOMODA_LEJOS`; si se pasa, bajar `VEL_ORB_ACOMODA`.
2. 🔴 **El saque:** que no se plante con 55, que empuje en la ventana y que la pelota rebote al arco.
3. **Por qué el saque salía recto** (quedó pendiente que el equipo lo explique).
4. **La espera de 400 ms:** que no salga a buscar con la pelota cerca.
5. **La cámara oscura:** que vea los tres colores en toda la cancha y que el LAB siga bien.

## 🔧 Qué queda por HACER — en orden

1. 🔴 **Antes de jugar: `PARTIDO-CON-SAQUE.bat`** con el arco que toque (con el TABLERO cerrado).
2. **Anotar qué hace en cada prueba:** dos renglones alcanzan.
3. Si les gusta el freno arreglado, pasarlo también al principal (hoy no se tocó, a pedido del equipo).

---

## Nota de método

**Hoy se cambió mucho y rápido.** Para no romper nada, cada cambio grande lo revisaron lectores que no lo habían escrito, y
encontraron cosas de verdad: el freno que no frenaba (que venía del 17/11), la pelota entre 10° y 18° que trababa todo, los
pulsitos estirados por el giroscopio. **Lo que falta es lo de siempre: probar y anotar.** Casi nada de la segunda mitad de
la clase llegó a verse en la cancha.

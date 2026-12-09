# 2026-12-08 — El cero que se corre, la patada nueva y el saque cerca de 60°

**Quiénes:** Máximo y Juanse (mesa del delantero) + Claude (código y revisión)
**Robot:** delantero (`ROBOT2`) · Teensy `15708680`
**PC:** la computadora móvil del equipo
**Programa en el robot al cerrar:** ❓ **no lo sé.** El equipo pidió "no lo cargues todavía" y **no vi cargado** nada de lo
de hoy. 🔴 **Antes de jugar: `PARTIDO-CON-SAQUE.bat`.** En el cartel: `empuja entre 55 y 65 grados` y
`desde los 30 s corrige el cero de a poco`.

---

## 📋 RESUMEN DE LA CLASE

| | |
|---|---|
| 🧭 **El cero se corre** | sin brújula, con los minutos el cero se va a la izquierda. **Idea del equipo, hecha:** después de 30 s, el cero se corrige de a poco cada vez que ve el arco rival |
| ⚽ **La patada** | `MS_PATADA` 450 → **500**, `TRIM_PATADA` 5 → **1**, `KP_PATADA` 6 → **3** (elegido por el equipo) |
| 🛑 **Después de patear** | se queda **frenado 200 ms** (no sigue empujando hacia el área) |
| 🎯 **El saque** | empuja **entre 55° y 65°** (antes entre 45° y 65°) |
| 📷 **Cámara de San Lorenzo** | el equipo guardó `1109conhorizonte SAN LORENZO.py`: amarillo `(60, 74, -10, 5, 20, 60)`, imagen oscura 0,7, horizonte 20 |
| 📝 **Las 3 vueltas sin patear al 0** | explicado en la bitácora del 01/12 (desde la otra compu): un hueco entre dos números. Arreglo propuesto, **sin hacer** |
| ❓ **Sin probar** | todo lo de hoy |

Todo en el **partido con saque** (y en el TABLERO lo que corresponde). El principal no se tocó.

---

## 1. 🧭 El cero que se corre a la izquierda

**Lo que ve el equipo:** al empezar, el rumbo cero está bien, pero con los minutos se corre de a poco a la izquierda.

**Por qué (explicación):** desde el 12/10 el giroscopio está **sin brújula** (con brújula el cero saltaba por los imanes de
los motores). Sin brújula no tiene ninguna referencia fija: suma cuánto gira, y cualquier error chiquito se acumula.

**La idea del equipo:** *"los primeros 30 segundos que se guíe por el 0 que tomó al encenderlo; después que vaya
corrigiendo el 0 a medida que ve el arco rival, no importa si lo ve de costado: siempre va a patear para la zona del
arco rival y no hacia la nuestra, como pasa si el 0 se tuerce demasiado."*

**Cómo quedó** (`corregirCeroConArco()`, se llama apenas se lee la cámara):
1. **Primeros 30 s** (`MS_CERO_FIJO`): el cero de arranque, como siempre.
2. **Después**, cada vez que ve el **arco rival** calcula hacia qué rumbo está (el rumbo de ahora menos el ángulo del arco
   en la cámara) y **acerca el cero un 10 %** hacia ahí (`PESO_CORRIGE_CERO`), como mucho una vez cada 0,2 s.
3. **Solo vistas firmes:** el arco visto 3 paquetes seguidos, a no más de 30° del frente (en el borde la cámara mide peor),
   con el robot girando a menos de 30 °/s (si gira rápido la imagen llega atrasada) y nunca durante el saque.
4. **Tope de seguridad:** el cero nunca se aleja más de **90°** del de arranque. Aunque confunda un color, no puede
   terminar apuntando a nuestro arco.

**Por qué de a poco:** si una vez la cámara se equivoca (el brillo, un robot amarillo), el cero casi no se mueve; el
corrimiento del giroscopio, que va siempre para el mismo lado, igual se corrige.

**En el monitor:** el cartel lo dice; cada 2° de corrimiento avisa `[cero] corregido con el arco: el cero esta corrido X
grados`; la telemetría muestra `cero=... (corrido X, N correcciones)`. Con `CORREGIR_CERO_CON_ARCO = false` queda como
antes.

⚠️ **A verificar:** la cuenta depende de para qué lado cuenta la cámara (+ a la izquierda) y para qué lado sube el
giroscopio (a la derecha, medido el 15/09). Si con el robot quieto mirando el arco el `corrido` **crece rápido para un
lado**, está al revés.

## 2. ⚽ La patada

El equipo preguntó cuál sería la combinación perfecta. **Lo que se sabe de mediciones anteriores:** sin corrección se va
mucho a la derecha (−28° el 22/09, −35° el 13/10); la pelota sale en los primeros ~200 ms, así que importa el **pico**, no
cómo termina; y hasta el 01/12 el giroscopio se trababa 0,2 s, muchas veces justo al principio de la patada.

Les propuse arrancar con 190 / 450 / TRIM 12 / KP 6 / KD 0,6 y **medir el TRIM con el TABLERO** (con `LAZO` en 0, subirlo
hasta que salga derecha sola). **El equipo eligió:**

| | antes | ahora |
|---|---|---|
| `VEL_PATADA` | 190 | 190 |
| `MS_PATADA` | 450 | **500** |
| `TRIM_PATADA` | 5 | **1** |
| `KP_PATADA` | 6,0 | **3,0** |
| `KD_PATADA` | 0,6 | 0,6 |

Cambiado también en el TABLERO (sus valores de arranque y los de la demo). **Qué esperar:** corrige menos fuerte; si al
arrancar la patada se tuerce a la derecha, lo primero es subir el TRIM.

**Después de patear, 200 ms frenado** (`MS_FRENO_POST_PATADA`, pedido del equipo): como la patada ya no retrocede, se
quedaba empujando y se metía en el área. Con 0 vuelve a salir directo a buscar. El saque sigue retrocediendo (155 × 300).

## 3. 🎯 El saque, más cerca de 60°

Estaba en 60°, pero empujaba apenas entraba entre 45° y 65°, o sea casi siempre a los ~45°. **`TOL_SAQUE_ANTES` 15 → 5:**
ahora empuja **entre 55° y 65°**. Tarda un poco más en llegar; si en 8 s no llega, juega normal sin sacar. También en el
TABLERO.

## 4. 📝 Las 3 vueltas sin patear al 0 (desde la otra compu)

Se escribió en la bitácora del 01/12 (commit `76efd0d`): para patear al cero pide la pelota a menos de **10°**, pero
rodeando solo la endereza si se corre más de **18°**. Entre 10° y 18° no hace ninguna de las dos cosas y da vueltas.
**Arreglo propuesto, sin hacer:** `TOL_ANG_ORB_ENTRA` 18 → 8 y `TOL_ANG_ORB_SALE` 9 → 4 (endereza más seguido; la vuelta
es un poco más lenta). Queda para decidir.

## 5. 🧪 El TABLERO

Sigue igual al partido con saque (se cambió la patada y el saque en los dos). Tres verificaciones de la prueba automática
tenían los números viejos escritos a mano (el TRIM, la ventana 45–65 y el 14 del botón `[-]`): ahora salen de los
valores de la demo. **Pasa: 3712 verificaciones.**

---

## ⚠️ Qué queda por VER

1. 🔴 **La corrección del cero:** que el `corrido` acompañe lo que se corre el giroscopio y no crezca para un lado mirando
   el arco de frente.
2. 🔴 **La patada nueva (500 / TRIM 1 / KP 3):** que salga derecha; mejor medirla en el TABLERO y mirar el pico.
3. **El freno de 200 ms después de patear:** que no se meta en el área.
4. **El saque entre 55° y 65°:** que llegue y la pelota rebote al arco.
5. **De lejos a veces se desvía** (lo dijo el profe el 01/12): ¿mira corrido antes de patear, la pelota sale de costado,
   o el robot gira mientras empuja?

## 🔧 Qué queda por HACER

1. 🔴 **Antes de jugar: `PARTIDO-CON-SAQUE.bat`** (con el TABLERO cerrado).
2. Decidir el arreglo de las 3 vueltas (18/9 → 8/4).
3. Preguntas que siguen abiertas: el lado para empezar a rodear viendo el arco, y el retroceso del saque.

---

## Nota de método

**La idea del cero fue del equipo, y era buena por un motivo que no estaba en la cuenta de antes:** el 17/11 se descartó
corregir el cero con la cámara porque de costado mide mal. Lo que el equipo vio es que **mal por unos grados no importa;
lo grave es patear hacia nuestro arco**, y eso esta corrección lo evita. Medido contra el riesgo real, no contra la
precisión, cambia la respuesta.

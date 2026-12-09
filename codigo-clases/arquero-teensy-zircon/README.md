# ARQUERO — Teensy 4.1 sobre placa Zircon

Carpeta del **robot arquero** del equipo de fútbol, Roboliga 2026. Todo lo de este robot vive
acá y no se mezcla con lo de las otras mesas.

> 🚨 **El equipo trabaja en DOS mesas a la vez, con DOS robots distintos.** Esta carpeta es la del
> **arquero**. Lo del **delantero** está en
> [`../delantero-teensy-zircon/`](../delantero-teensy-zircon/).
>
> **Los dos robots están cableados distinto** — por eso existe el `#define ROBOT1` / `ROBOT2`.
> Un programa del delantero cargado en el arquero mueve las ruedas equivocadas, compila igual y
> parece que el robot está roto. No está roto: es el `#define`.
>
> Ya pasó una vez que una mesa dio de baja la bitácora de la otra creyendo que se contradecían.
> **Antes de corregir la medición de otro, fijate si está hablando de tu robot.**

## Este robot

| | |
|---|---|
| Puesto | **ARQUERO** |
| Se compila con | **`#define ROBOT1`** |
| Placa | Teensy 4.1 sobre Zircon Rev v15 |
| Cámara | OpenMV H7, por `Serial1` (pines 0 y 1) a 19200 |
| Giroscopio | BNO055 en I2C `0x28` (pines 18 y 19) |

### Mapa de ruedas — MEDIDO en banco, no deducido

| Pines | Driver | Rueda |
|---|---|---|
| 2 / 5 / 3 | U5 | **izquierda** |
| 8 / 7 / 6 | U17 | **derecha** |
| 11 / 12 / 4 | U7 | **trasera** |

### Mapa de sensores de línea — MEDIDO en banco

| Pin | Posición |
|---|---|
| A12 | **adelante** |
| A13 | **atrás izquierda** |
| A11 | **atrás derecha** |

Más claro = número más alto. En cancha: verde 356 y 465, línea blanca ~760,
**umbral 620**. Los dos de atrás no son iguales entre sí — 110 puntos de
diferencia sobre el mismo verde. Ver
[la bitácora del 11/08](bitacora/2026-08-11-sensores-de-linea-y-arquero-completo.md).

### La cámara no habla en centímetros — MEDIDO en cancha el 25/08

**2,87 unidades de cámara = 1 centímetro real.** La cámara de este robot está a **~8 cm del
piso**, no a los 18,7 cm para los que la calibraron en 2025, y por eso estira todas las
distancias por un factor parejo.

| Pelota (regla) | 10 cm | 20 cm | 30 cm | 40 cm | 50 cm |
|---|---|---|---|---|---|
| Dice la cámara | 28 | 58 | 89 | 117 | 142 |

El factor es **parejo** (2,80 a 2,97), así que se corrige dividiendo — no hace falta tabla. La
conversión se aplica **en el Teensy**: el programa de la cámara no se toca, porque es el mismo
que usa el delantero. Ver
[la bitácora del 25/08](bitacora/2026-08-25-tabla-de-conversion-de-la-camara.md).

⚠️ Medido entre 10 y 50 cm. **El eje Y (desvío lateral) todavía no se midió.**

⚠️ Los comentarios del código 2025 dicen izquierda/derecha **al revés** — están escritos mirando
al robot de frente en vez de desde el robot. La tabla de arriba es lo medido. Ver
[la bitácora de identificación](bitacora/2026-07-28-identificacion-arquero.md).

## Cómo está organizado

| Carpeta | Qué hay |
|---|---|
| [`bitacora/`](bitacora/) | Una entrada por clase: qué se probó, qué pasó, y los números |
| [`pruebas/`](pruebas/) | Programas para **medir y diagnosticar**. Responden una pregunta y paran |
| [`funciona/`](funciona/) | Lo que ya **anda de punta a punta** y se puede usar |

### `pruebas/`

| Prueba | Responde |
|---|---|
| [`ver-camara/`](pruebas/ver-camara/) | ¿La cámara está hablando? ¿Ve la pelota, y a qué distancia? |
| [`ver-linea/`](pruebas/ver-linea/) | Los tres sensores de línea en vivo. Cuál es cuál |
| [`buscar-sensores/`](pruebas/buscar-sensores/) | ¿En qué pines están los sensores? Lee las 18 entradas a la vez |
| [`calibrar-linea/`](pruebas/calibrar-linea/) | Verde vs. blanco en la cancha, sin cable. Calcula el umbral |
| [`probar-freno/`](pruebas/probar-freno/) | ¿Esta placa puede frenar los motores, o solo soltarlos? |
| [`cuadrado-lento/`](pruebas/cuadrado-lento/) | Con el peso encima, ¿anda derecho? (giros por cronómetro) |
| [`cuadrado-giroscopo/`](pruebas/cuadrado-giroscopo/) | Lo mismo con lazo cerrado de rumbo |
| [`calibrar-15cm/`](pruebas/calibrar-15cm/) | ¿Cuánto tiempo de motor es una distancia dada? |
| [`tabla-camara/`](pruebas/tabla-camara/) | ¿Cuánto exagera la cámara la distancia, y exagera parejo? |
| [`medir-ancho/`](pruebas/medir-ancho/) | ¿Cuánto tarda en ir de costado de una línea a la otra, y cuánto hasta la mitad? Lo guarda en la EEPROM y lo informa por USB |
| [`medir-ancho-sin-giro/`](pruebas/medir-ancho-sin-giro/) | Lo mismo, pero si el giroscopio no contesta mide igual sin él |
| [`mapa-linea/`](pruebas/mapa-linea/) | Histograma de todo lo que vieron los sensores de línea, sin cable ni umbral previo |
| [`buscar-i2c/`](pruebas/buscar-i2c/) | ¿Está el giroscopio en el bus? Escanea los tres buses cada 2 s, para menear el conector |
| [`probar-giroscopo/`](pruebas/probar-giroscopo/) | Solo el BNO055: lo busca en 0x28 y 0x29, no se cuelga, y muestra la calibración |
| [`monitor-robot/`](pruebas/monitor-robot/) | ⭐ **El tablero del robot.** Giroscopio, sensores de luz y cámara en una pantalla que se refresca en su lugar, con teclas: reiniciar el giroscopio, reiniciar el Teensy, cambiar de modo |
| [`derecho-y-vuelta/`](pruebas/derecho-y-vuelta/) | ¿Cuánto se tuerce el robot al avanzar, y cuánto lo arregla el heading-hold del delantero? Mide con y sin corrección en la misma corrida y guarda el historial en la EEPROM |
| [`cuando-se-cae/`](pruebas/cuando-se-cae/) | ¿A qué potencia de motor se muere el giroscopio? Sube la potencia por rampa y anota el umbral. Hoy en modo vigilancia (sin motores) para menear el cable. Con `PROBAR.bat` |
| [`ir-al-medio/`](pruebas/ir-al-medio/) | ⭐ Volver al centro del arco usando las líneas: busca el lateral, el fondo y el área para saber dónde está en los dos ejes, y recién entonces cruza al medio por tiempo. Se puede apoyar en cualquier lado de la cancha |
| [`ver-prediccion/`](pruebas/ver-prediccion/) | ⭐ ¿La predicción de la pelota acierta? Dibuja una regla con dos marcas: dónde **está** y dónde se **predice**. Si la P queda detrás de la o, el signo está invertido. Con `MIRAR.bat` |
| [`velocidad-giro/`](pruebas/velocidad-giro/) | ⭐ ¿A qué fuerza **empieza a girar** sobre su eje? Con teclas se sube y baja el PWM, y el giroscopio mide los grados por segundo, así "giró" o "zumbó" deja de ser una impresión. **Medido el 17/11: 35, la mitad de lo que se suponía.** Con `GIRO.bat` |
| [`rapido-derecho/`](pruebas/rapido-derecho/) | Va **derecho para adelante a 200** (con rampa y giroscopio) hasta que un sensor de línea ve blanco, o 2,5 s. El sensor que ya ve blanco quieto al arrancar no cuenta. Prueba simple de velocidad (13/11). Sin probar en cancha |
| [`probar-diagonal/`](pruebas/probar-diagonal/) | ⭐ **La ida del despeje en diagonal, con teclas** (`mirar.bat`): q/e/w diagonal izquierda/derecha/derecho, y se cambian el costado, el avance, la duración, la rampa, `LADO_FRENTE`, `LADO_TRASERA`, **cada rueda en %** y el giroscopio. Al final dice cuántos grados se torció. Para ajustar la diagonal sin que gire (08/12) |
| [`giroscopo-dfrobot/`](pruebas/giroscopo-dfrobot/) | El mismo BNO055 con la librería de DFRobot en vez de Adafruit. Si contesta acá y no allá, el problema era la librería |
| [`ajustar-movimientos/`](pruebas/ajustar-movimientos/) | ⭐ **Para ajustar solos la prolijidad.** El robot hace un movimiento (de costado, despeje, retroceso, seguir la pelota) con el código del partido, el giroscopio mide cuánto se torció y zigzagueó, y da una nota y qué número tocar. Los números se cambian con teclas, sin compilar, y la tecla `v` dice qué copiar al partido. Con `AJUSTAR.bat` |
| [`herramientas/`](pruebas/herramientas/) | Compilar, cargar y hablarle al robot **sin el Arduino IDE**. `cargar.py` carga cualquier programa sin PowerShell (lo usan `AJUSTAR.bat`, el tablero y los `CARGAR-*.bat`) |
| [`tablero/`](pruebas/tablero/) | ⭐ **EL TABLERO DEL ARQUERO** (08/11), copiado del del delantero: una ventana con pestañas. **PARTIDO** (cambiar los valores de la 0921 y cargarla, con `PARTIDO.bat`), PELOTA, SENSORES, MOVIMIENTOS, **CANCHA** (preparar una cancha nueva sin internet) y CONSOLA, con modo sin cable. Se abre con `TABLERO.bat`, o `TABLERO-DEMO.bat` para practicar sin robot. Sin probar con el robot de verdad. **24/11:** MOVIMIENTOS 6 hace el despeje del partido de ese día; la pestaña PARTIDO **todavía no acepta** la barrida de ±90° ni los giros a 40 (no deja guardar, y su autoprueba falla en "el programa de partido") |
| [`tecnica-challenge/`](pruebas/tecnica-challenge/) | **La técnica challenge** (08/11): lateral y al medio, al primer arco hasta la línea del área, vuelta de 180, al otro arco hasta su línea, otra vuelta, busca la pelota de a pasitos y la despeja. Con `CARGAR-TECNICA-CHALLENGE.bat`. **No es para jugar** |

### `funciona/`

| Programa | Qué hace |
|---|---|
| [`partido-0921/`](funciona/partido-0921/) | ⭐ **ESTRATEGIA 1, EL QUE SE USA PARA JUGAR (desde el 03/11).** El programa de los amistosos del 21/09, que el equipo vio "mucho más confiable", con los cambios del 03/11 (margen 20 cm, sin predicción, espera de plano, límite lateral, ir al medio al arrancar). Es la **0921k**, y desde el **24/11** queda así: despeje **220 durante 533 ms** con rampa en cada motor de 10 cada 15 ms, se endereza a 40 antes de volver y **vuelve a 100**; **la barrida del 17/11** (a los 4 s sin pelota gira de corrido hasta ±90° a fuerza **40**, frena 0,25 s en las puntas y al verla, y va de costado hasta 3 s para ponerse enfrente); **todos los giros sobre el eje a 40** (girar con las tres ruedas arranca con 35, medido el 17/11); seguir de costado a 15 por cm (70 a 160); rueda de atrás 80, corrección de rumbo 2,5 y 0, rampa general 17. Manda una línea por el cable con la versión y el sello. **Se carga con [`ELEGIR-ESTRATEGIA.bat`](ELEGIR-ESTRATEGIA.bat) (1)**: la pestaña PARTIDO del tablero todavía no acepta los números del 24/11. Ver las bitácoras del [03/11](bitacora/2026-11-03-el-programa-del-21-09-vuelve-a-la-cancha.md), [10/11 al 13/11](bitacora/2026-11-10-el-despeje-nuevo-la-barrida-y-elegir-estrategia.md), [17/11](bitacora/2026-11-17-la-barrida-arreglada-y-el-giro-cuesta-la-mitad.md) y [24/11](bitacora/2026-11-24-todo-a-40-el-despeje-a-220-y-la-barrida-que-no-se-corta.md) |
| [`estrategia-2/`](funciona/estrategia-2/) | **ESTRATEGIA 2** (09/11): el arquero se mueve solo de costado **con los sensores de atrás arriba de la línea del área**, para no alejarse del arco. Versión B, 2026-11-10d: costado 130, despeje 160 con rampa en cada motor, espera a quedar plano, se endereza y vuelve a 80. No tiene patrulla ni tablero. Se carga con [`ELEGIR-ESTRATEGIA.bat`](ELEGIR-ESTRATEGIA.bat) (2). Tiene 3 problemas conocidos sin arreglar (bitácora del 09/11, §4) |
| [`../respaldos/partido-0921i/`](respaldos/partido-0921i/), [`../respaldos/partido-0921j/`](respaldos/partido-0921j/) | 🧊 Copias exactas de la 0921i (09/11, patrulla a los dos laterales) y de la 0921j (10/11, la i + el despeje de la estrategia 2). No se tocan |
| [`partido-0921h/`](funciona/partido-0921h/) | La 0921f con **la patrulla para los dos lados** (una al izquierdo, la siguiente al derecho). 08/11, sin probar. El tablero no la maneja |
| [`partido-0921c/`](funciona/partido-0921c/), [`partido-0921d/`](funciona/partido-0921d/) | Versiones intermedias del 03/11, guardadas para comparar. La **d** es la última que se probó en cancha |
| [`../respaldos/partido-0921f/`](respaldos/partido-0921f/) | 🧊 Copia exacta de la 0921f (la del 03/11). No se toca |
| [`seguir-y-despejar/`](funciona/seguir-y-despejar/) | El arquero con todo lo nuevo (0.1103: panel de control, diagonal, mirar antes de salir, registro de despejes). Desde el 03/11 **no se usa para jugar** |
| [`../respaldos/partido-2026-09-21/`](respaldos/partido-2026-09-21/) | 🧊 **Copia exacta del programa de los amistosos del 21/09** (de GitHub, commit `d93aaaf`). No se toca |
| [`../respaldos/estable1013conlimiteslaterales/`](respaldos/estable1013conlimiteslaterales/) | 🧊 **Copia congelada de la version ESTABLE 0.1013** (13/10): patrulla a los 10 s, limite lateral que vuelve al medio y despeje de 35 cm. No se toca. Es la ultima que el equipo declaro estable |
| [`../respaldos/estable-0.0929/`](respaldos/estable-0.0929/) | 🧊 **Copia congelada de la version ESTABLE 0.0929** (29/09). No se toca. Si algo se rompe experimentando, se carga esta y el robot vuelve a como estaba |
| [`despeje-pelota/`](funciona/despeje-pelota/) | Solo el despeje, sin seguimiento. Más simple para probar de a una cosa |

## Cargar un programa

**Lo más fácil para jugar: [`ELEGIR-ESTRATEGIA.bat`](ELEGIR-ESTRATEGIA.bat)** (13/11). Doble clic,
escribir **1** (la estrategia 1, el programa de juego: `funciona/partido-0921`) o **2** (la estrategia 2,
el arquero sobre la línea del área: `funciona/estrategia-2`), y después **S** para cargar. Enter solo o
**0** sale sin cargar nada. Antes de cargar mira que el robot enchufado sea el arquero y que no haya
ningún Teensy en MODO CARGA (con `tablero.py --quien`, como el tablero), compila sin tocar el robot,
mira de nuevo y recién ahí carga con `cargar.py`. Carga lo que haya en esa carpeta (con los cambios
del tablero, si los hay). 🚨 El robot arranca solo apenas termina de cargar: batería apagada. Para
probar la ventana sin cargar nada: `ELEGIR-ESTRATEGIA.bat --sin-cargar`.

Cada carpeta trae su `platformio.ini`, y el `.ino` se llama igual que la carpeta para que también
se abra tal cual con el **Arduino IDE** (Placa → Teensy 4.1).

Desde la carpeta del programa:

```bash
pio run -e teensy41 -t upload
```

O sin abrir ningún IDE, con los scripts de [`pruebas/herramientas/`](pruebas/herramientas/).

## Cosas que muerden

**Cargar un sketch reinicia el Teensy.** Los programas que arrancan solos empiezan su cuenta
regresiva apenas termina la carga. Cargá con la batería apagada, o frená en el acto.

**El giroscopio se alimenta de la batería, no del USB.** Con la batería apagada contesta que
existe pero devuelve puros ceros. Si ves rumbo `0.0`, lo primero que se revisa es la batería.

**No hay botón de arranque.** Los motores salen a andar apenas hay energía. Apoyalo donde querés
que arranque **antes** de conectar la batería.

**Apoyalo quieto y RECIÉN AHÍ prendelo** (21/09: 5 de 5 veces anduvo el giroscopio así). El
giroscopio se calibra quedándose quieto unos segundos después de prender, y lo pierde en cada
apagado. Si lo apagás, esperá unos 10 s antes de volver a prenderlo.

**Con el USB enchufado, prender la batería NO reinicia el Teensy.** Ya estaba prendido por el USB,
arrancó sin batería (sin giroscopio) y se queda en ese estado. Desenchufá el USB y después prendé.

**Sí hay freno, pero hay que pedirlo.** `parar()` sólo suelta los motores y el robot sigue de
largo; `frenar()` los cortocircuita y lo detiene en el acto. Medido el 18/08: las dos formas de
pedir el freno funcionan en esta placa. Ojo que **la que usamos se parece a soltar** — mismo
estado de las patas de dirección, y la diferencia está en el PWM.

## Regla de oro

**Nada está validado hasta que alguien lo ve andar.** Anoten los resultados en
[`bitacora/`](bitacora/) — con los números, no con "anduvo".

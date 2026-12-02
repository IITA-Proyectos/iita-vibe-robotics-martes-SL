# 2026-12-01 (martes): el empujón de 25 cm y la barrida a los 2,5 s

**Quiénes:** Diego y Laureano (cancha y pedidos) + Claude (código y carga)
**Robot:** el **ARQUERO**, Teensy `13348550`
**Modificado:** `funciona/partido-0921` (la 0921k)

## Lo que se hizo

1. **Se subió a GitHub todo lo del 24/11** (commit `caad5de`, con su bitácora).
2. **`pruebas/probar-ruedas`** (teclas 1, 2 y 3, una rueda cada una) se cargó para probar los motores. *"Ni llega a moverse"*: arranca a fuerza 90, y casi seguro la batería estaba apagada. Con el USB solo, los motores no tienen fuerza.
3. **El avance después del despeje:**
   - Pedido: *"sumale 15 cm"*. Después: *"cambiale a 25"*, que es **25 cm en total**.
   - Cambio: `MS_EXTRA_EMPUJON_DESPEJE` 70 → 520 → **300**. Después de volver a la línea avanza 450 + 300 ms a 100, unos 25 cm.
   - El empujón del arranque sigue en 450 ms.
   - **Cargado**, sello `20261201-200946`.
4. **La barrida empieza antes:**
   - Pedido: *"en vez de esperar 4 segundos que espere 2,5"*.
   - Cambio: `MS_SIN_PELOTA_PARA_BARRER` 4000 → **2500**, sello `20261201-205556`.
   - 🚨 **No se llegó a cargar**: se terminó la clase con el robot desenchufado.

Los números se cambiaron con las funciones de guardar del tablero: copia en `pruebas/tablero/copias-partido` y una línea en `registro.txt`.

## Qué queda pendiente

- 🔴 **Cargar la versión `20261201-205556`**, la de la barrida a los 2,5 s, y probarla.
- 🔴 **El cable USB:** sigue el falso contacto. Varias veces la compu no veía el robot hasta volver a enchufarlo.
- Lo demás sigue como en la bitácora del 24/11:
  - la cámara (`ver-camara` dice "no llega NADA");
  - la pestaña PARTIDO del tablero sin adaptar;
  - MOVIMIENTOS 6 con los 4 números viejos;
  - el sensor de adelante.

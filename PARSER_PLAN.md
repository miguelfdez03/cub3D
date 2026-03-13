# Parser Plan (cub3D)

Este documento resume que tenemos que implementar/mejorar en el parser para cumplir la subject de `cub3D`.

## 1. Requisitos obligatorios de la subject

1. El programa debe aceptar un archivo con extension `.cub`.
2. El mapa debe contener solo `0`, `1`, `N`, `S`, `E`, `W` y espacios.
3. Debe existir exactamente 1 jugador (`N/S/E/W`).
4. El mapa debe estar cerrado por paredes.
5. El bloque de mapa debe ser el ultimo del archivo.
6. Los elementos `NO`, `SO`, `WE`, `EA`, `F`, `C` pueden aparecer en cualquier orden antes del mapa.
7. Entre elementos no-mapa se permiten lineas vacias.
8. En elementos no-mapa se permiten uno o mas espacios entre identificador y valor.
9. `F` y `C` deben ser `R,G,B` con cada componente en rango `[0,255]`.
10. Ante cualquier error: imprimir `Error\n` + mensaje explicito y salir limpiamente.

## 2. Estado actual (resumen rapido)

Fortalezas actuales:
1. Validacion de caracteres del mapa.
2. Validacion de cierre de mapa con flood fill.
3. Deteccion de multiples jugadores o ausencia de jugador.

Huecos a corregir:
1. `parse_rgb` no es estricto (puede aceptar casos invalidos o UB con menos de 3 componentes).
2. No se estan rechazando lineas vacias dentro del bloque de mapa.
3. No hay error explicito para claves de config duplicadas (`NO/SO/WE/EA/F/C`).
4. Faltan validaciones finas de formato (trailing basura, casos limite).

## 3. Tareas tecnicas por prioridad

## P0 (critico)
1. Reescribir parseo de RGB para exigir formato exacto:
   - exactamente 3 componentes,
   - solo digitos (con espacios externos permitidos),
   - sin texto extra,
   - rango 0..255.
2. Rechazar lineas vacias dentro del mapa (una vez empieza el mapa no puede haber huecos).
3. Detectar y rechazar claves de configuracion duplicadas.
4. Mantener salida uniforme: `Error\n<mensaje>`.

## P1 (robustez)
1. Verificar que la ruta de textura no este vacia tras trim.
2. Endurecer control de extension `.cub` (que termine en `.cub`, no solo que lo contenga).
3. Validar que tras completar config no aparezcan lineas de config mezcladas con mapa.
4. Revisar liberaciones en rutas de error para evitar leaks.

## P2 (mantenibilidad)
1. Separar parser en funciones pequenas:
   - `parse_identifier_line`,
   - `parse_color_component`,
   - `read_map_block`,
   - `validate_config_complete`.
2. Estandarizar mensajes de error.
3. Agregar comentarios cortos en bloques complejos.

## 4. Archivos objetivo

1. `src/parser/parser.c`
   - parseo de config,
   - parseo RGB,
   - lectura del bloque de mapa,
   - flujo principal de parseo.
2. `src/parser/validations.c`
   - mantener validaciones actuales,
   - ajustar si aparece algun caso borde nuevo.
3. `include/cub3d.h`
   - prototipos nuevos si se crean helpers.

## 5. Matriz minima de tests .cub

## Validos
1. `config` en orden aleatorio + mapa valido cerrado.
2. Mapa con espacios internos validos.
3. Multiples lineas vacias entre elementos de config.

## Invalidos (deben fallar)
1. Extension invalida (no `.cub`).
2. Falta un identificador (`NO`, `SO`, `WE`, `EA`, `F` o `C`).
3. Identificador duplicado (`NO` duplicado, `F` duplicado, etc.).
4. RGB con menos de 3 componentes (`220,10`).
5. RGB con mas de 3 componentes (`220,10,0,5`).
6. RGB con letras (`22a,10,0`).
7. RGB fuera de rango (`300,10,0`).
8. Caracter invalido en mapa.
9. Mapa abierto.
10. Ningun jugador.
11. Multiples jugadores.
12. Linea vacia dentro del bloque de mapa.
13. Configuracion despues de comenzar el mapa.

## 6. Criterio de terminado

Se considera terminado cuando:
1. Todos los tests anteriores pasan segun corresponda (validos/invalidos).
2. No hay leaks en rutas de exito y error.
3. No hay crashes ante entradas malformadas.
4. El parser cumple los puntos obligatorios de la subject.

## 7. Siguiente paso recomendado

Implementar primero P0 en `src/parser/parser.c` y, al terminar, ejecutar la matriz minima de tests para cerrar parser antes de tocar extras del proyecto.

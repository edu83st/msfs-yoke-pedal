# Pendientes

Anotados después del vuelo KMSP → KMWM en el Cessna 152 en MSFS 2024 (2026-11-07).

## Potenciómetros de potencia, mezcla y trim

En el simulador quedan oscilando, y movimientos mínimos provocan efectos muy grandes. Plan: reconstruir el hardware
de esa parte del dispositivo (acelerador en A2, mezcla en A3, trim en A9).

## Centro de los ejes del yoke y de los pedales

Cuesta mantener el cero en alerones (X, A0), profundidad (Y, A1) y pedales (Z, A8). Mejorar el centrado, ya sea
mecánico (resortes, retén) o en el firmware (zona muerta alrededor del centro).

## Frenos en los pedales

Ver si se pueden agregar frenos de pie a los pedales. Necesita dos ejes analógicos más, o al menos dos botones.

Hecho en parte (2026-11-21): un pulsador bajo el pedal derecho en el pin 1 (TXO), botón 14 en MSFS, asignado a
"Frenos". Frena las dos ruedas a la vez; los frenos diferenciales siguen pendientes.

## Joystick analógico en el yoke para mover la cabeza

Un mini joystick analógico en el yoke para mirar dentro y fuera de la cabina sin depender tanto del Tobii.
Necesita dos entradas analógicas más; falta ver si al Pro Micro le quedan pines libres para eso y para los frenos.

## Botón de zoom que se desconfigura

El botón del yoke asignado al zoom de la vista deja de funcionar en el simulador, y hay que reiniciar MSFS para que
vuelva. Falta averiguar si es el perfil de controles de MSFS 2024 o el botón en sí (los botones 0 y 2 son
normalmente cerrados e invertidos en el firmware).

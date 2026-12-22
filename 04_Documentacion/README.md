# Documentación de hardware

| Carpeta / archivo | Contenido |
| --- | --- |
| `KiCad_ECG_Directa/` | PCB final `ECG_Directa` (**KiCad 10.0**), a una cara (pistas en B.Cu), unos 140 × 84 mm, para fabricación artesanal con cloruro férrico |
| `KiCad_esquematico_V6/` | Esquemático completo (revisión V6) con todas las etapas, conectores de interfaz y alimentación |
| `imagenes/pcb_ecg_directa_cobre.png` | Capa de cobre para impresión 1:1 |
| `imagenes/montaje_ECG_Directa.png` | Guía de montaje: ubicación y valor de cada componente, pines de los conectores y polaridad de los diodos |

## Datos de montaje
- R21 y R22 = 1 MΩ (diseño 964 kΩ). C15 = dos capacitores de 2,2 µF en paralelo.
- Los capacitores de película de 1 a 3,3 µF van parados o inclinados.
- W1–W3 son puentes de alambre por el lado de los componentes.
- Los integrados (AD620, 2 × TL072, MCP6002) van en zócalo.
- Conector de alimentación J3: 1 = +5 V, 2 = GND, 3 = −5 V, 4 = +3,3 V.
- J6 (NUCLEO): 3V3, TX (D8), GND. J8/J9: entrada y salida del optoacoplador PC817. J7: adaptador USB–TTL. J2: salida al ADC (A0).

## Fuente y aislamiento
- Batería 1 (9 V) → 1N4007 → DIP 1 → 7805 (+5 V) y VIN de la NUCLEO (JP5 en VIN, posición 3-4).
- Batería 2 (9 V) → 1N4007 → DIP 2 → 7905 (−5 V).
- PC817: ánodo ← TX (PA9), cátodo → 220 Ω → GND; colector → RX del adaptador USB–TTL con 1 kΩ a su VCC; emisor → GND del adaptador.

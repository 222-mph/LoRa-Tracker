# LoRa Tracker — ESP32 + RYLR998 + RYS352A

Sistema de rastreo de activos de bajo consumo y largo alcance, sin dependencia de redes celulares. Un transmisor portátil adquiere su posición mediante un módulo GNSS y la envía por LoRa a un receptor estacionario, que publica los datos en un dashboard web accesible desde cualquier navegador en la red local.

## Arquitectura

- **Transmisor:** ESP32 + RYS352A (GPS) + RYLR998 (LoRa). Valida el fix GNSS (≥4 satélites, HDOP < 5.0) y envía `lat,lon` cada 5 segundos.
- **Receptor:** ESP32 + RYLR998 + Wi-Fi. Parsea los paquetes `+RCV=...`, sirve un mapa interactivo (Leaflet + CARTO) y guarda hasta 7 días de historial en el navegador (IndexedDB).

## Características

- Comunicación LoRa punto a punto a 915 MHz (configurable).
- Mapa oscuro con marcador en tiempo real y polilínea de recorrido.
- Historial local de 7 días con limpieza automática.
- Botones para alternar entre **Ubicación actual** y **Recorrido completo**.
- Indicadores de estado: señal LoRa, GPS, transmisión y timestamp.
- Cálculo de distancia acumulada (fórmula de Haversine).
- Servidor web embebido en el ESP32 (sin dependencias externas de backend).

## Hardware

| Componente | Cantidad |
| :--- | :--- |
| ESP32 DevKit (ESP32-D0WD-V3) | 2 |
| Módulo LoRa RYLR998 (915 MHz) | 2 |
| Módulo GNSS RYS352A | 1 |
| Antenas para RYLR998 | 2 |
| LED + resistencia 220 Ω | 2 |

> **Advertencia:** Ambos módulos operan a **3.3 V**. No los alimentes desde `Vin` (5 V). Durante la grabación del firmware, desconecta el módulo LoRa para evitar interferencias con los pines de strapping del ESP32.

## Estructura del proyecto

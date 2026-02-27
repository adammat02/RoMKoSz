# RoMKoSz - Robot Mobilny na Kołach Szwedzkich

![Robot Photo](./images/romek.JPEG)

## 📋 Spis Treści

- [Opis Projektu](#opis-projektu)
- [Funkcjonalności](#funkcjonalności)
- [Specyfikacja Techniczna](#specyfikacja-techniczna)
- [Architektura Systemu](#architektura-systemu)
- [Czujniki i Sensory](#czujniki-i-sensory)
- [Konfiguracja Sprzętowa](#konfiguracja-sprzętowa)
- [Struktura Oprogramowania](#struktura-oprogramowania)

## 🤖 Opis Projektu

RoMKoSz to zaawansowany robot mobilny wyposażony w **koła szwedzkie** (mecanum wheels), zaprojektowany i zbudowany w ramach projektu z przedmiotu "Sterowniki Robotów" na Politechnice Wrocławskiej. Robot umożliwia precyzyjne poruszanie się w dowolnym kierunku na płaszczyźnie dzięki napędowi holonomicznemu.

### Główne Cechy

- **Napęd holonomiczny** - możliwość ruchu w dowolnym kierunku bez konieczności obracania się
- **Autonomiczna nawigacja** - system omijania przeszkód i przejazd z punktu A do B
- **Sterowanie ręczne** - możliwość kontroli za pomocą kontrolera przez Raspberry Pi 5
- **Odometria i IMU** - precyzyjne określanie pozycji i orientacji w przestrzeni
- **Konstrukcja 3D** - kompletna konstrukcja mechaniczna wykonana w technologii druku 3D

## ⚡ Funkcjonalności

### Tryby Pracy

1. **Tryb Ręczny**
   - Sterowanie przez kontroler podłączony do Raspberry Pi 5
   - Bezpośrednie przekazywanie poleceń do mikrokontrolera STM32
   - Płynna kontrola prędkości i kierunku ruchu

2. **Tryb Autonomiczny**
   - Automatyczne przemieszczanie się z punktu A do B
   - Wykrywanie i omijanie przeszkód
   - Obliczanie optymalnej trasy

### Możliwości Ruchu

- Ruch do przodu/tyłu
- Ruch w lewo/prawo (bez obracania)
- Obrót w miejscu
- Ruch po dowolnej trajektorii
- Kombinacja wszystkich powyższych

## 🔧 Specyfikacja Techniczna

### Mikrokontroler

- **Model:** STM32 Nucleo-L476RG
- **Procesor:** ARM Cortex-M4
- **Taktowanie:** Skonfigurowane dla optymalnej wydajności
- **Pamięć:** Flash + SRAM

### Napęd

- **Silniki:** 4x SJ01 z przekładnią 120:1
- **Napięcie:** 6V
- **Prędkość:** 160 RPM
- **Sterownik:** DFRobot TB6612 Quad Motor Driver Shield
- **Enkodery:** 4 enkodery optyczne (po jednym na silnik)

### Komunikacja

- **USART2** - komunikacja debug z komputerem (115200 baud)
- **SPI3** - komunikacja z Raspberry Pi 5 (tryb slave)
- **I2C1** - IMU (akcelerometr + żyroskop)
- **I2C2, I2C3** - czujniki ToF

## 📡 Czujniki i Sensory

### Jednostka Inercyjna (IMU)

- **LSM6DS3TR-C** - 6-osiowy czujnik ruchu
  - Akcelerometr 3-osiowy
  - Żyroskop 3-osiowy
  - Komunikacja: I2C1

### Magnetometr

- **LIS3MDL** - 3-osiowy magnetometr
  - Pomiar pola magnetycznego
  - Wyznaczanie orientacji (kompas)
  - Komunikacja: I2C3

### Czujniki Odległości

#### Ultradźwiękowy

- **HC-SR04**
  - Zasięg: 2cm - 400cm
  - Pomiar czasu odbicia fali ultradźwiękowej
  - Pin ECHO: PC8 (TIM8_CH1)
  - Pin TRIG: PC8 (TIM8_CH3)

#### Laserowe (ToF)

- **2x VL53L0X**
  - Dokładność: ±3%
  - Zasięg: do 2m
  - Komunikacja: I2C2, I2C3
  - Time-of-Flight technology

### Monitorowanie Baterii

- **ADC1** - pomiar napięcia baterii
  - Kanał 3 (PC2)
  - Rozdzielczość: 12-bit
  - Określanie stanu naładowania

## 🏗️ Architektura Systemu

### Hierarchia Kontroli

```
Raspberry Pi 5 (Kontroler)
        ↓ SPI
STM32 Nucleo-L476RG (Sterownik Główny)
        ↓
    ├─→ DFRobot TB6612 (Sterownik Silników)
    │       ↓
    │   4x Silnik + Enkoder
    │
    ├─→ Czujniki I2C (IMU, Magnetometr, ToF)
    │
    └─→ Czujnik Ultradźwiękowy
```

### Timery (TIM)

| Timer | Funkcja             | Kanały   |
| ----- | ------------------- | -------- |
| TIM1  | PWM - Silniki 1 i 2 | CH3, CH4 |
| TIM2  | Enkoder 4           | CH1, CH2 |
| TIM3  | Enkoder 1           | CH1, CH2 |
| TIM4  | Enkoder 2           | CH1, CH2 |
| TIM5  | Enkoder 3           | CH1, CH2 |
| TIM6  | Timer główny (1ms)  | -        |
| TIM8  | HC-SR04 + PWM       | CH1, CH3 |
| TIM15 | PWM - Silniki 3 i 4 | CH1, CH2 |

## 💻 Struktura Oprogramowania

### Moduły Główne

#### `encoders.c/h`

Obsługa enkoderów silników:

- Odczyt pozycji z timerów w trybie encodera
- Obliczanie prędkości kątowej
- Konwersja impulsów na odległość

#### `drive.c/h`

Sterowanie napędem:

- Ustawienie kierunku obrotów
- Kontrola prędkości (PWM)
- Interfejs do kontroli 4 silników

#### `mecanum.c/h`

Kinematyka kół szwedzkich:

- Obliczenia kinematyki odwrotnej
- Transformacja prędkości (Vx, Vy, ω) na prędkości kół
- Kompensacja poślizgu

#### `pid.c/h`

Regulatory PID:

- Kontrola prędkości silników
- Stabilizacja ruchu
- Parametry: Kp, Ki, Kd

#### `quad_motor.c/h`

Zarządzanie 4 silnikami:

- Synchronizacja pracy silników
- Obliczanie odometrii
- Zarządzanie enkodami

#### `hacontrol.c/h`

Kontroler wysokiego poziomu:

- Przełączanie między trybami
- Zarządzanie stanem robota
- Koordynacja modułów

#### `rpi_communication.c/h`

Komunikacja z Raspberry Pi:

- Protokół SPI (slave)
- Odbieranie poleceń
- Wysyłanie danych telemetrycznych

#### `robotstate.c/h`

Stan robota:

- Przechowywanie aktualnej pozycji
- Orientacja (roll, pitch, yaw)
- Prędkości

### Czujniki - Sterowniki

#### `lsm6ds3tr.c/h`

- Inicjalizacja akcelerometru i żyroskopu
- Odczyt surowych danych
- Kalibracja

#### `lis3mdl.c/h`

- Inicjalizacja magnetometru
- Odczyt pola magnetycznego
- Kompensacja hard/soft iron

#### `tof_vl53l0x.c/h`

- Inicjalizacja czujników ToF
- Pomiar odległości
- Obsługa wielu czujników na jednej szynie I2C

#### `ultrasonic.c/h`

- Generowanie impulsu wyzwalającego
- Pomiar czasu odbicia
- Obliczanie odległości

#### `bat.c/h`

- Odczyt ADC
- Konwersja na napięcie
- Określanie poziomu naładowania

## Konstrukcja Mechaniczna

- Kompletna konstrukcja wykonana w technologii **druku 3D**
- Optymalizacja pod kątem rozmieszczenia komponentów
- Mocowania dla:
  - STM32 Nucleo
  - DFRobot Shield
  - Raspberry Pi 5
  - Baterii
  - Czujników
- Koła szwedzkie

## 🔌 Płytka Zasilająca

Dedykowana płytka PCB zapewniająca:

- Zasilanie wszystkich komponentów
- Konwersję napięć (5V, 3.3V)
- Zabezpieczenia przeciążeniowe
- Złącza dla czujników
- LED diagnostyczne

---


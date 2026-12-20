# Biblioteca de preseturi V2.1.0

Generată din `tools/gen_presets.py` (sursa de adevăr: de modificat acolo, apoi regenerat în `Source/DSP/FactoryPresets.h`). Gain-uri în dB: **T** = Transient, **N** = Tonal. Q este cel afișat în plug-in. „Side” / „Mid” = banda lucrează doar pe acel canal.

Reguli verificate automat la generare: Master ≤ 1,8 dB pe bandă, Mix Bus ≤ 3,2 dB, roluri ≤ 6 dB, Fix ≤ 2,5 dB; plaja dinamică ≤ 3 dB la Master; fără bell-uri la mai puțin de 5 % distanță; Master și Mix Bus încep cu Low Cut; nume unice; maximum 8 benzi.


## EDM

### Master - Transparent  
*sursă general, Separation 40 %, Decay 45 ms*

1. Low Cut 25 Hz 24 dB/oct
2. Low Cut 120 Hz 12 dB/oct · Side
3. Bell 55 Hz Q 1 · T +0.3 · N +0.6
4. Bell 260 Hz Q 1.1 · T +0 · N -0.8
5. Bell 3.2 kHz Q 0.9 · T +0.8 · N +0
6. High Shelf 11 kHz Q 1 · T +0.6 · N +1

### Master - Glue  
*sursă general, Separation 53 %, Decay 41 ms*

1. Low Cut 25 Hz 24 dB/oct
2. Low Cut 120 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 55 Hz Q 1 · T +0.18 · N +0.48
5. Bell 260 Hz Q 1.1 · T +0 · N -0.4 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 3.2 kHz Q 0.9 · T +0.64 · N +0
7. High Shelf 11 kHz Q 1 · T +0.48 · N +0.9

### Master - Modern Bright  
*sursă general, Separation 57 %, Decay 39 ms*

1. Low Cut 25 Hz 24 dB/oct
2. Low Cut 120 Hz 12 dB/oct · Side
3. Bell 260 Hz Q 1.1 · T +0 · N -0.8
4. Bell 3.2 kHz Q 0.9 · T +1.2 · N +0
5. Bell 4.8 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 11 kHz Q 1 · T +0.9 · N +1.4


## Techno & Bass

### Master - Transparent  
*sursă general, Separation 37 %, Decay 50 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Bell 48 Hz Q 1 · T +0.2 · N +0.8
4. Bell 220 Hz Q 1.1 · T +0 · N -1
5. Bell 2.5 kHz Q 0.9 · T +0.7 · N +0
6. High Shelf 10 kHz Q 1 · T +0.4 · N +0.6

### Master - Glue  
*sursă general, Separation 50 %, Decay 46 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 48 Hz Q 1 · T +0.12 · N +0.64
5. Bell 220 Hz Q 1.1 · T +0 · N -0.5 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 2.5 kHz Q 0.9 · T +0.56 · N +0
7. High Shelf 10 kHz Q 1 · T +0.32 · N +0.54

### Master - Modern Bright  
*sursă general, Separation 54 %, Decay 44 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Bell 220 Hz Q 1.1 · T +0 · N -1
4. Bell 2.5 kHz Q 0.9 · T +1.05 · N +0
5. Bell 3.75 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 10 kHz Q 1 · T +0.6 · N +0.84


## Drum & Bass

### Master - Transparent  
*sursă general, Separation 43 %, Decay 38 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Bell 52 Hz Q 1 · T +0.3 · N +0.6
4. Bell 300 Hz Q 1.2 · T +0 · N -1
5. Bell 3.5 kHz Q 0.9 · T +1 · N +0
6. High Shelf 12 kHz Q 1 · T +0.8 · N +1

### Master - Glue  
*sursă general, Separation 56 %, Decay 34 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 52 Hz Q 1 · T +0.18 · N +0.48
5. Bell 300 Hz Q 1.2 · T +0 · N -0.5 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 3.5 kHz Q 0.9 · T +0.8 · N +0
7. High Shelf 12 kHz Q 1 · T +0.64 · N +0.9

### Master - Modern Bright  
*sursă general, Separation 60 %, Decay 32 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Bell 300 Hz Q 1.2 · T +0 · N -1
4. Bell 3.5 kHz Q 0.9 · T +1.5 · N +0
5. Bell 5.25 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 12 kHz Q 1 · T +1.2 · N +1.4


## Dubstep & Future Bass

### Master - Transparent  
*sursă general, Separation 40 %, Decay 48 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Bell 45 Hz Q 1 · T +0 · N +0.8
4. Bell 240 Hz Q 1.1 · T +0 · N -1.2
5. Bell 2.8 kHz Q 0.9 · T +0.6 · N +0.3
6. High Shelf 10 kHz Q 1 · T +0 · N +1.2

### Master - Glue  
*sursă general, Separation 53 %, Decay 44 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 45 Hz Q 1 · T +0 · N +0.64
5. Bell 240 Hz Q 1.1 · T +0 · N -0.6 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 2.8 kHz Q 0.9 · T +0.48 · N +0.24
7. High Shelf 10 kHz Q 1 · T +0 · N +1.08

### Master - Modern Bright  
*sursă general, Separation 57 %, Decay 42 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Bell 240 Hz Q 1.1 · T +0 · N -1.2
4. Bell 2.8 kHz Q 0.9 · T +0.9 · N +0.36
5. Bell 4.2 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 10 kHz Q 1 · T +0 · N +1.68


## Trance

### Master - Transparent  
*sursă general, Separation 37 %, Decay 50 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Low Cut 120 Hz 12 dB/oct · Side
3. Bell 60 Hz Q 1 · T +0.2 · N +0.5
4. Bell 250 Hz Q 1.1 · T +0 · N -0.8
5. Bell 4 kHz Q 0.9 · T +0.6 · N +0
6. High Shelf 12 kHz Q 1 · T +0.5 · N +1.2

### Master - Glue  
*sursă general, Separation 50 %, Decay 46 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Low Cut 120 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 60 Hz Q 1 · T +0.12 · N +0.4
5. Bell 250 Hz Q 1.1 · T +0 · N -0.4 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 4 kHz Q 0.9 · T +0.48 · N +0
7. High Shelf 12 kHz Q 1 · T +0.4 · N +1.08

### Master - Modern Bright  
*sursă general, Separation 54 %, Decay 44 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Low Cut 120 Hz 12 dB/oct · Side
3. Bell 250 Hz Q 1.1 · T +0 · N -0.8
4. Bell 4 kHz Q 0.9 · T +0.9 · N +0
5. Bell 6 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 12 kHz Q 1 · T +0.75 · N +1.68


## Afro & Amapiano

### Master - Transparent  
*sursă general, Separation 43 %, Decay 42 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Bell 50 Hz Q 1 · T +0 · N +0.8
4. Bell 280 Hz Q 1.1 · T +0 · N -0.8
5. Bell 2.2 kHz Q 0.9 · T +0.6 · N +0.4
6. High Shelf 10 kHz Q 1 · T +0.5 · N +0.8

### Master - Glue  
*sursă general, Separation 56 %, Decay 38 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 50 Hz Q 1 · T +0 · N +0.64
5. Bell 280 Hz Q 1.1 · T +0 · N -0.4 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 2.2 kHz Q 0.9 · T +0.48 · N +0.32
7. High Shelf 10 kHz Q 1 · T +0.4 · N +0.72

### Master - Modern Bright  
*sursă general, Separation 60 %, Decay 36 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Bell 280 Hz Q 1.1 · T +0 · N -0.8
4. Bell 2.2 kHz Q 0.9 · T +0.9 · N +0.48
5. Bell 3.3 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 10 kHz Q 1 · T +0.75 · N +1.12


## Hip-Hop & Trap

### Master - Transparent  
*sursă general, Separation 45 %, Decay 42 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Bell 45 Hz Q 1 · T +0.3 · N +0.8
4. Bell 250 Hz Q 1.1 · T +0 · N -1.2
5. Bell 3 kHz Q 0.9 · T +0.8 · N +0.4
6. High Shelf 11 kHz Q 1 · T +0 · N +0.8

### Master - Glue  
*sursă general, Separation 58 %, Decay 38 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 45 Hz Q 1 · T +0.18 · N +0.64
5. Bell 250 Hz Q 1.1 · T +0 · N -0.6 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 3 kHz Q 0.9 · T +0.64 · N +0.32
7. High Shelf 11 kHz Q 1 · T +0 · N +0.72

### Master - Modern Bright  
*sursă general, Separation 62 %, Decay 36 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Bell 250 Hz Q 1.1 · T +0 · N -1.2
4. Bell 3 kHz Q 0.9 · T +1.2 · N +0.48
5. Bell 4.5 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 11 kHz Q 1 · T +0 · N +1.12


## R&B & Soul

### Master - Transparent  
*sursă general, Separation 35 %, Decay 55 ms*

1. Low Cut 28 Hz 18 dB/oct
2. Low Cut 120 Hz 12 dB/oct · Side
3. Bell 60 Hz Q 1 · T +0 · N +0.5
4. Bell 300 Hz Q 1 · T +0 · N -0.6
5. Bell 3 kHz Q 0.9 · T +0.3 · N +0.6
6. High Shelf 10 kHz Q 1 · T +0 · N +1

### Master - Glue  
*sursă general, Separation 48 %, Decay 51 ms*

1. Low Cut 28 Hz 18 dB/oct
2. Low Cut 120 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 60 Hz Q 1 · T +0 · N +0.4
5. Bell 300 Hz Q 1 · T +0 · N -0.3 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 3 kHz Q 0.9 · T +0.24 · N +0.48
7. High Shelf 10 kHz Q 1 · T +0 · N +0.9

### Master - Modern Bright  
*sursă general, Separation 52 %, Decay 49 ms*

1. Low Cut 28 Hz 18 dB/oct
2. Low Cut 120 Hz 12 dB/oct · Side
3. Bell 300 Hz Q 1 · T +0 · N -0.6
4. Bell 3 kHz Q 0.9 · T +0.45 · N +0.72
5. Bell 4.5 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 10 kHz Q 1 · T +0 · N +1.4


## Pop

### Master - Transparent  
*sursă general, Separation 39 %, Decay 45 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Low Cut 130 Hz 12 dB/oct · Side
3. Bell 60 Hz Q 1 · T +0 · N +0.4
4. Bell 280 Hz Q 1.1 · T +0 · N -0.8
5. Bell 3.5 kHz Q 0.9 · T +0.8 · N +0.5
6. High Shelf 12 kHz Q 1 · T +0.6 · N +1.2

### Master - Glue  
*sursă general, Separation 52 %, Decay 41 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Low Cut 130 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 60 Hz Q 1 · T +0 · N +0.32
5. Bell 280 Hz Q 1.1 · T +0 · N -0.4 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 3.5 kHz Q 0.9 · T +0.64 · N +0.4
7. High Shelf 12 kHz Q 1 · T +0.48 · N +1.08

### Master - Modern Bright  
*sursă general, Separation 56 %, Decay 39 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Low Cut 130 Hz 12 dB/oct · Side
3. Bell 280 Hz Q 1.1 · T +0 · N -0.8
4. Bell 3.5 kHz Q 0.9 · T +1.2 · N +0.6
5. Bell 5.25 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 12 kHz Q 1 · T +0.9 · N +1.68


## Reggaeton & Latin

### Master - Transparent  
*sursă general, Separation 43 %, Decay 40 ms*

1. Low Cut 25 Hz 24 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Bell 50 Hz Q 1 · T +0 · N +0.8
4. Bell 250 Hz Q 1.1 · T +0 · N -0.8
5. Bell 3 kHz Q 0.9 · T +1 · N +0.4
6. High Shelf 11 kHz Q 1 · T +0.4 · N +0.8

### Master - Glue  
*sursă general, Separation 56 %, Decay 36 ms*

1. Low Cut 25 Hz 24 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 50 Hz Q 1 · T +0 · N +0.64
5. Bell 250 Hz Q 1.1 · T +0 · N -0.4 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 3 kHz Q 0.9 · T +0.8 · N +0.32
7. High Shelf 11 kHz Q 1 · T +0.32 · N +0.72

### Master - Modern Bright  
*sursă general, Separation 60 %, Decay 34 ms*

1. Low Cut 25 Hz 24 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Bell 250 Hz Q 1.1 · T +0 · N -0.8
4. Bell 3 kHz Q 0.9 · T +1.5 · N +0.48
5. Bell 4.5 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 11 kHz Q 1 · T +0.6 · N +1.12


## Rock & Metal

### Master - Transparent  
*sursă general, Separation 35 %, Decay 38 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Low Cut 140 Hz 12 dB/oct · Side
3. Bell 70 Hz Q 1 · T +0 · N +0.4
4. Bell 350 Hz Q 1 · T +0 · N -1
5. Bell 3.5 kHz Q 0.9 · T +0.8 · N +0.5
6. High Shelf 10 kHz Q 1 · T +0.4 · N +0.6

### Master - Glue  
*sursă general, Separation 48 %, Decay 34 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Low Cut 140 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 70 Hz Q 1 · T +0 · N +0.32
5. Bell 350 Hz Q 1 · T +0 · N -0.5 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 3.5 kHz Q 0.9 · T +0.64 · N +0.4
7. High Shelf 10 kHz Q 1 · T +0.32 · N +0.54

### Master - Modern Bright  
*sursă general, Separation 52 %, Decay 32 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Low Cut 140 Hz 12 dB/oct · Side
3. Bell 350 Hz Q 1 · T +0 · N -1
4. Bell 3.5 kHz Q 0.9 · T +1.2 · N +0.6
5. Bell 5.25 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 10 kHz Q 1 · T +0.6 · N +0.84


## Acoustic & Jazz

### Master - Transparent  
*sursă general, Separation 30 %, Decay 60 ms*

1. Low Cut 28 Hz 18 dB/oct
2. Low Cut 150 Hz 12 dB/oct · Side
3. Bell 80 Hz Q 1 · T +0 · N +0.3
4. Bell 300 Hz Q 0.9 · T +0 · N -0.5
5. Bell 3 kHz Q 0.9 · T +0 · N +0.5
6. High Shelf 12 kHz Q 1 · T +0 · N +0.8

### Master - Glue  
*sursă general, Separation 43 %, Decay 56 ms*

1. Low Cut 28 Hz 18 dB/oct
2. Low Cut 150 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 80 Hz Q 1 · T +0 · N +0.24
5. Bell 300 Hz Q 0.9 · T +0 · N -0.25 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 3 kHz Q 0.9 · T +0 · N +0.4
7. High Shelf 12 kHz Q 1 · T +0 · N +0.72

### Master - Modern Bright  
*sursă general, Separation 47 %, Decay 54 ms*

1. Low Cut 28 Hz 18 dB/oct
2. Low Cut 150 Hz 12 dB/oct · Side
3. Bell 300 Hz Q 0.9 · T +0 · N -0.5
4. Bell 3 kHz Q 0.9 · T +0 · N +0.6
5. Bell 4.5 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 12 kHz Q 1 · T +0 · N +1.12


## Lo-fi & Chill

### Master - Transparent  
*sursă general, Separation 33 %, Decay 65 ms*

1. Low Cut 30 Hz 18 dB/oct
2. Low Cut 140 Hz 12 dB/oct · Side
3. Bell 70 Hz Q 1 · T +0.2 · N +0.3
4. Bell 300 Hz Q 1 · T +0 · N -0.5
5. Bell 2 kHz Q 0.9 · T +0 · N +0.4
6. High Shelf 12 kHz Q 1 · T +0 · N -1

### Master - Glue  
*sursă general, Separation 46 %, Decay 61 ms*

1. Low Cut 30 Hz 18 dB/oct
2. Low Cut 140 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 70 Hz Q 1 · T +0.12 · N +0.24
5. Bell 300 Hz Q 1 · T +0 · N -0.25 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 2 kHz Q 0.9 · T +0 · N +0.32
7. High Shelf 12 kHz Q 1 · T +0 · N -0.9

### Master - Modern Bright  
*sursă general, Separation 50 %, Decay 59 ms*

1. Low Cut 30 Hz 18 dB/oct
2. Low Cut 140 Hz 12 dB/oct · Side
3. Bell 300 Hz Q 1 · T +0 · N -0.5
4. Bell 2 kHz Q 0.9 · T +0 · N +0.48
5. Bell 3 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 12 kHz Q 1 · T +0 · N -1.4


## Synthwave

### Master - Transparent  
*sursă general, Separation 40 %, Decay 55 ms*

1. Low Cut 26 Hz 24 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Bell 55 Hz Q 1 · T +0 · N +0.6
4. Bell 260 Hz Q 1.1 · T +0 · N -0.8
5. Bell 3 kHz Q 0.9 · T +0.8 · N +0
6. High Shelf 11 kHz Q 1 · T +0.4 · N +1

### Master - Glue  
*sursă general, Separation 53 %, Decay 51 ms*

1. Low Cut 26 Hz 24 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 55 Hz Q 1 · T +0 · N +0.48
5. Bell 260 Hz Q 1.1 · T +0 · N -0.4 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 3 kHz Q 0.9 · T +0.64 · N +0
7. High Shelf 11 kHz Q 1 · T +0.32 · N +0.9

### Master - Modern Bright  
*sursă general, Separation 57 %, Decay 49 ms*

1. Low Cut 26 Hz 24 dB/oct
2. Low Cut 110 Hz 12 dB/oct · Side
3. Bell 260 Hz Q 1.1 · T +0 · N -0.8
4. Bell 3 kHz Q 0.9 · T +1.2 · N +0
5. Bell 4.5 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 11 kHz Q 1 · T +0.6 · N +1.4


## Cinematic

### Master - Transparent  
*sursă general, Separation 25 %, Decay 80 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Bell 40 Hz Q 1 · T +0 · N +0.5
4. Bell 250 Hz Q 0.9 · T +0 · N -0.4
5. Bell 3 kHz Q 0.9 · T +0 · N +0.4
6. High Shelf 12 kHz Q 1 · T +0 · N +0.8

### Master - Glue  
*sursă general, Separation 38 %, Decay 76 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 40 Hz Q 1 · T +0 · N +0.4
5. Bell 250 Hz Q 0.9 · T +0 · N -0.2 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 3 kHz Q 0.9 · T +0 · N +0.32
7. High Shelf 12 kHz Q 1 · T +0 · N +0.72

### Master - Modern Bright  
*sursă general, Separation 42 %, Decay 74 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 100 Hz 12 dB/oct · Side
3. Bell 250 Hz Q 0.9 · T +0 · N -0.4
4. Bell 3 kHz Q 0.9 · T +0 · N +0.48
5. Bell 4.5 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 12 kHz Q 1 · T +0 · N +1.12


## Romanian Music

### Master - Transparent  
*sursă general, Separation 33 %, Decay 55 ms*

1. Low Cut 28 Hz 18 dB/oct
2. Low Cut 130 Hz 12 dB/oct · Side
3. Bell 70 Hz Q 1 · T +0 · N +0.4
4. Bell 300 Hz Q 1 · T +0 · N -0.8
5. Bell 2.8 kHz Q 0.9 · T +0.5 · N +0.8
6. High Shelf 10 kHz Q 1 · T +0 · N +0.8

### Master - Glue  
*sursă general, Separation 46 %, Decay 51 ms*

1. Low Cut 28 Hz 18 dB/oct
2. Low Cut 130 Hz 12 dB/oct · Side
3. Low Shelf 110 Hz Q 1 · T +0 · N +0.5
4. Bell 70 Hz Q 1 · T +0 · N +0.32
5. Bell 300 Hz Q 1 · T +0 · N -0.4 · dinamic Tonal: Compress, prag -26 dB, raport 2:1, plajă 2.2 dB
6. Bell 2.8 kHz Q 0.9 · T +0.4 · N +0.64
7. High Shelf 10 kHz Q 1 · T +0 · N +0.72

### Master - Modern Bright  
*sursă general, Separation 50 %, Decay 49 ms*

1. Low Cut 28 Hz 18 dB/oct
2. Low Cut 130 Hz 12 dB/oct · Side
3. Bell 300 Hz Q 1 · T +0 · N -0.8
4. Bell 2.8 kHz Q 0.9 · T +0.75 · N +0.96
5. Bell 4.2 kHz Q 1.6 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 2.5:1, plajă 2 dB
6. High Shelf 10 kHz Q 1 · T +0 · N +1.12


## EDM

### Mix Bus - Subtle  
*sursă general, Separation 54 %, Decay 38 ms*

1. Low Cut 21 Hz 18 dB/oct
2. Bell 58 Hz Q 1.1 · T +1.44 · N -0.3
3. Bell 260 Hz Q 1.1 · T +0 · N -1.44
4. Bell 3.2 kHz Q 0.9 · T +1.28 · N +0
5. High Shelf 11 kHz Q 1 · T +1.14 · N +1.2

### Mix Bus - Punchy  
*sursă general, Separation 68 %, Decay 28 ms*

1. Low Cut 21 Hz 18 dB/oct
2. Bell 58 Hz Q 1.2 · T +2.7 · N -0.6
3. Bell 260 Hz Q 1.3 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.72 kHz Q 1 · T +2.36 · N -0.3
5. Bell 8.32 kHz Q 1.2 · T +1 · N +0
6. High Shelf 11 kHz Q 1 · T +1.24 · N +1

### Mix Bus - Wide  
*sursă general, Separation 62 %, Decay 34 ms*

1. Low Cut 21 Hz 18 dB/oct
2. Low Cut 100 Hz 18 dB/oct · Side
3. Bell 58 Hz Q 1.1 · T +1.08 · N +0.4 · Mid
4. Bell 260 Hz Q 1.1 · T +0 · N -1.28
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Techno & Bass

### Mix Bus - Subtle  
*sursă general, Separation 52 %, Decay 42 ms*

1. Low Cut 18 Hz 18 dB/oct
2. Bell 52 Hz Q 1.1 · T +1.12 · N -0.3
3. Bell 220 Hz Q 1.1 · T +0 · N -1.8
4. Bell 2.5 kHz Q 0.9 · T +1.12 · N +0
5. High Shelf 10 kHz Q 1 · T +0.86 · N +0.72

### Mix Bus - Punchy  
*sursă general, Separation 66 %, Decay 32 ms*

1. Low Cut 18 Hz 18 dB/oct
2. Bell 52 Hz Q 1.2 · T +2.1 · N -0.6
3. Bell 220 Hz Q 1.3 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.125 kHz Q 1 · T +2.14 · N -0.3
5. Bell 6.5 kHz Q 1.2 · T +1 · N +0
6. High Shelf 10 kHz Q 1 · T +0.96 · N +0.6

### Mix Bus - Wide  
*sursă general, Separation 60 %, Decay 38 ms*

1. Low Cut 18 Hz 18 dB/oct
2. Low Cut 90 Hz 18 dB/oct · Side
3. Bell 52 Hz Q 1.1 · T +0.84 · N +0.4 · Mid
4. Bell 220 Hz Q 1.1 · T +0 · N -1.6
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Drum & Bass

### Mix Bus - Subtle  
*sursă general, Separation 58 %, Decay 32 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 60 Hz Q 1.1 · T +1.28 · N -0.3
3. Bell 300 Hz Q 1.2 · T +0 · N -1.8
4. Bell 3.5 kHz Q 0.9 · T +1.6 · N +0
5. High Shelf 12 kHz Q 1 · T +1.42 · N +1.2

### Mix Bus - Punchy  
*sursă general, Separation 72 %, Decay 22 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 60 Hz Q 1.2 · T +2.4 · N -0.6
3. Bell 300 Hz Q 1.4 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.975 kHz Q 1 · T +2.8 · N -0.3
5. Bell 9.1 kHz Q 1.2 · T +1 · N +0
6. High Shelf 12 kHz Q 1 · T +1.52 · N +1

### Mix Bus - Wide  
*sursă general, Separation 66 %, Decay 28 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 90 Hz 18 dB/oct · Side
3. Bell 60 Hz Q 1.1 · T +0.96 · N +0.4 · Mid
4. Bell 300 Hz Q 1.2 · T +0 · N -1.6
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Dubstep & Future Bass

### Mix Bus - Subtle  
*sursă general, Separation 50 %, Decay 44 ms*

1. Low Cut 18 Hz 18 dB/oct
2. Bell 50 Hz Q 1.1 · T +0.8 · N -0.3
3. Bell 240 Hz Q 1.1 · T +0 · N -2.16
4. Bell 2.8 kHz Q 0.9 · T +0.96 · N +0.36
5. High Shelf 10 kHz Q 1 · T +0.3 · N +1.44

### Mix Bus - Punchy  
*sursă general, Separation 64 %, Decay 34 ms*

1. Low Cut 18 Hz 18 dB/oct
2. Bell 50 Hz Q 1.2 · T +1.5 · N -0.6
3. Bell 240 Hz Q 1.3 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.38 kHz Q 1 · T +1.92 · N -0.3
5. Bell 7.28 kHz Q 1.2 · T +1 · N +0
6. High Shelf 10 kHz Q 1 · T +0.4 · N +1.2

### Mix Bus - Wide  
*sursă general, Separation 58 %, Decay 40 ms*

1. Low Cut 18 Hz 18 dB/oct
2. Low Cut 90 Hz 18 dB/oct · Side
3. Bell 50 Hz Q 1.1 · T +0.6 · N +0.4 · Mid
4. Bell 240 Hz Q 1.1 · T +0 · N -1.92
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Trance

### Mix Bus - Subtle  
*sursă general, Separation 52 %, Decay 40 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 60 Hz Q 1.1 · T +1.28 · N -0.3
3. Bell 250 Hz Q 1.1 · T +0 · N -1.44
4. Bell 4 kHz Q 0.9 · T +0.96 · N +0
5. High Shelf 12 kHz Q 1 · T +1 · N +1.44

### Mix Bus - Punchy  
*sursă general, Separation 66 %, Decay 30 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 60 Hz Q 1.2 · T +2.4 · N -0.6
3. Bell 250 Hz Q 1.3 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 3.4 kHz Q 1 · T +1.92 · N -0.3
5. Bell 10.4 kHz Q 1.2 · T +1 · N +0
6. High Shelf 12 kHz Q 1 · T +1.1 · N +1.2

### Mix Bus - Wide  
*sursă general, Separation 60 %, Decay 36 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 100 Hz 18 dB/oct · Side
3. Bell 60 Hz Q 1.1 · T +0.96 · N +0.4 · Mid
4. Bell 250 Hz Q 1.1 · T +0 · N -1.28
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Afro & Amapiano

### Mix Bus - Subtle  
*sursă general, Separation 52 %, Decay 40 ms*

1. Low Cut 20 Hz 18 dB/oct
2. Bell 55 Hz Q 1.1 · T +1.12 · N -0.3
3. Bell 280 Hz Q 1.1 · T +0 · N -1.44
4. Bell 2.2 kHz Q 0.9 · T +0.96 · N +0.48
5. High Shelf 10 kHz Q 1 · T +1 · N +0.96

### Mix Bus - Punchy  
*sursă general, Separation 66 %, Decay 30 ms*

1. Low Cut 20 Hz 18 dB/oct
2. Bell 55 Hz Q 1.2 · T +2.1 · N -0.6
3. Bell 280 Hz Q 1.3 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 1.87 kHz Q 1 · T +1.92 · N -0.3
5. Bell 5.72 kHz Q 1.2 · T +1 · N +0
6. High Shelf 10 kHz Q 1 · T +1.1 · N +0.8

### Mix Bus - Wide  
*sursă general, Separation 60 %, Decay 36 ms*

1. Low Cut 20 Hz 18 dB/oct
2. Low Cut 90 Hz 18 dB/oct · Side
3. Bell 55 Hz Q 1.1 · T +0.84 · N +0.4 · Mid
4. Bell 280 Hz Q 1.1 · T +0 · N -1.28
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Hip-Hop & Trap

### Mix Bus - Subtle  
*sursă general, Separation 54 %, Decay 38 ms*

1. Low Cut 18 Hz 18 dB/oct
2. Bell 60 Hz Q 1.1 · T +1.2 · N -0.3
3. Bell 250 Hz Q 1.1 · T +0 · N -2.16
4. Bell 3 kHz Q 0.9 · T +1.28 · N +0.48
5. High Shelf 11 kHz Q 1 · T +0.3 · N +0.96

### Mix Bus - Punchy  
*sursă general, Separation 68 %, Decay 28 ms*

1. Low Cut 18 Hz 18 dB/oct
2. Bell 60 Hz Q 1.2 · T +2.25 · N -0.6
3. Bell 250 Hz Q 1.3 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.55 kHz Q 1 · T +2.36 · N -0.3
5. Bell 7.8 kHz Q 1.2 · T +1 · N +0
6. High Shelf 11 kHz Q 1 · T +0.4 · N +0.8

### Mix Bus - Wide  
*sursă general, Separation 62 %, Decay 34 ms*

1. Low Cut 18 Hz 18 dB/oct
2. Low Cut 90 Hz 18 dB/oct · Side
3. Bell 60 Hz Q 1.1 · T +0.9 · N +0.4 · Mid
4. Bell 250 Hz Q 1.1 · T +0 · N -1.92
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## R&B & Soul

### Mix Bus - Subtle  
*sursă general, Separation 46 %, Decay 48 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 65 Hz Q 1.1 · T +0.8 · N -0.3
3. Bell 300 Hz Q 1 · T +0 · N -1.08
4. Bell 3 kHz Q 0.9 · T +0.48 · N +0.72
5. High Shelf 10 kHz Q 1 · T +0.3 · N +1.2

### Mix Bus - Punchy  
*sursă general, Separation 60 %, Decay 38 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 65 Hz Q 1.2 · T +1.5 · N -0.6
3. Bell 300 Hz Q 1.2 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.55 kHz Q 1 · T +1.26 · N -0.3
5. Bell 7.8 kHz Q 1.2 · T +1 · N +0
6. High Shelf 10 kHz Q 1 · T +0.4 · N +1

### Mix Bus - Wide  
*sursă general, Separation 54 %, Decay 44 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 100 Hz 18 dB/oct · Side
3. Bell 65 Hz Q 1.1 · T +0.6 · N +0.4 · Mid
4. Bell 300 Hz Q 1 · T +0 · N -0.96
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Pop

### Mix Bus - Subtle  
*sursă general, Separation 50 %, Decay 42 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 70 Hz Q 1.1 · T +0.96 · N -0.3
3. Bell 280 Hz Q 1.1 · T +0 · N -1.44
4. Bell 3.5 kHz Q 0.9 · T +1.28 · N +0.6
5. High Shelf 12 kHz Q 1 · T +1.14 · N +1.44

### Mix Bus - Punchy  
*sursă general, Separation 64 %, Decay 32 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 70 Hz Q 1.2 · T +1.8 · N -0.6
3. Bell 280 Hz Q 1.3 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.975 kHz Q 1 · T +2.36 · N -0.3
5. Bell 9.1 kHz Q 1.2 · T +1 · N +0
6. High Shelf 12 kHz Q 1 · T +1.24 · N +1.2

### Mix Bus - Wide  
*sursă general, Separation 58 %, Decay 38 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 110 Hz 18 dB/oct · Side
3. Bell 70 Hz Q 1.1 · T +0.72 · N +0.4 · Mid
4. Bell 280 Hz Q 1.1 · T +0 · N -1.28
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Reggaeton & Latin

### Mix Bus - Subtle  
*sursă general, Separation 54 %, Decay 36 ms*

1. Low Cut 21 Hz 18 dB/oct
2. Bell 58 Hz Q 1.1 · T +1.28 · N -0.3
3. Bell 250 Hz Q 1.1 · T +0 · N -1.44
4. Bell 3 kHz Q 0.9 · T +1.6 · N +0.48
5. High Shelf 11 kHz Q 1 · T +0.86 · N +0.96

### Mix Bus - Punchy  
*sursă general, Separation 68 %, Decay 26 ms*

1. Low Cut 21 Hz 18 dB/oct
2. Bell 58 Hz Q 1.2 · T +2.4 · N -0.6
3. Bell 250 Hz Q 1.3 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.55 kHz Q 1 · T +2.8 · N -0.3
5. Bell 7.8 kHz Q 1.2 · T +1 · N +0
6. High Shelf 11 kHz Q 1 · T +0.96 · N +0.8

### Mix Bus - Wide  
*sursă general, Separation 62 %, Decay 32 ms*

1. Low Cut 21 Hz 18 dB/oct
2. Low Cut 90 Hz 18 dB/oct · Side
3. Bell 58 Hz Q 1.1 · T +0.96 · N +0.4 · Mid
4. Bell 250 Hz Q 1.1 · T +0 · N -1.28
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Rock & Metal

### Mix Bus - Subtle  
*sursă general, Separation 48 %, Decay 34 ms*

1. Low Cut 26 Hz 18 dB/oct
2. Bell 90 Hz Q 1.1 · T +1.28 · N -0.3
3. Bell 350 Hz Q 1 · T +0 · N -1.8
4. Bell 3.5 kHz Q 0.9 · T +1.28 · N +0.6
5. High Shelf 10 kHz Q 1 · T +0.86 · N +0.72

### Mix Bus - Punchy  
*sursă general, Separation 62 %, Decay 24 ms*

1. Low Cut 26 Hz 18 dB/oct
2. Bell 90 Hz Q 1.2 · T +2.4 · N -0.6
3. Bell 350 Hz Q 1.2 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.975 kHz Q 1 · T +2.36 · N -0.3
5. Bell 9.1 kHz Q 1.2 · T +1 · N +0
6. High Shelf 10 kHz Q 1 · T +0.96 · N +0.6

### Mix Bus - Wide  
*sursă general, Separation 56 %, Decay 30 ms*

1. Low Cut 26 Hz 18 dB/oct
2. Low Cut 120 Hz 18 dB/oct · Side
3. Bell 90 Hz Q 1.1 · T +0.96 · N +0.4 · Mid
4. Bell 350 Hz Q 1 · T +0 · N -1.6
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Acoustic & Jazz

### Mix Bus - Subtle  
*sursă general, Separation 40 %, Decay 54 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 100 Hz Q 1.1 · T +0.64 · N -0.3
3. Bell 300 Hz Q 0.9 · T +0 · N -0.9
4. Bell 3 kHz Q 0.9 · T +0 · N +0.6
5. High Shelf 12 kHz Q 1 · T +0.3 · N +0.96

### Mix Bus - Punchy  
*sursă general, Separation 54 %, Decay 44 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 100 Hz Q 1.2 · T +1.2 · N -0.6
3. Bell 300 Hz Q 1.1 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.55 kHz Q 1 · T +0.6 · N -0.3
5. Bell 7.8 kHz Q 1.2 · T +1 · N +0
6. High Shelf 12 kHz Q 1 · T +0.4 · N +0.8

### Mix Bus - Wide  
*sursă general, Separation 48 %, Decay 50 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 130 Hz 18 dB/oct · Side
3. Bell 100 Hz Q 1.1 · T +0.48 · N +0.4 · Mid
4. Bell 300 Hz Q 0.9 · T +0 · N -0.8
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Lo-fi & Chill

### Mix Bus - Subtle  
*sursă general, Separation 44 %, Decay 62 ms*

1. Low Cut 26 Hz 18 dB/oct
2. Bell 80 Hz Q 1.1 · T +0.8 · N -0.3
3. Bell 300 Hz Q 1 · T +0 · N -0.9
4. Bell 2 kHz Q 0.9 · T +0 · N +0.48
5. High Shelf 12 kHz Q 1 · T +0.3 · N -1.2

### Mix Bus - Punchy  
*sursă general, Separation 58 %, Decay 52 ms*

1. Low Cut 26 Hz 18 dB/oct
2. Bell 80 Hz Q 1.2 · T +1.5 · N -0.6
3. Bell 300 Hz Q 1.2 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 1.7 kHz Q 1 · T +0.6 · N -0.3
5. Bell 5.2 kHz Q 1.2 · T +1 · N +0
6. High Shelf 12 kHz Q 1 · T +0.4 · N -1

### Mix Bus - Wide  
*sursă general, Separation 52 %, Decay 58 ms*

1. Low Cut 26 Hz 18 dB/oct
2. Low Cut 120 Hz 18 dB/oct · Side
3. Bell 80 Hz Q 1.1 · T +0.6 · N +0.4 · Mid
4. Bell 300 Hz Q 1 · T +0 · N -0.8
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Synthwave

### Mix Bus - Subtle  
*sursă general, Separation 50 %, Decay 48 ms*

1. Low Cut 22 Hz 18 dB/oct
2. Bell 58 Hz Q 1.1 · T +1.12 · N -0.3
3. Bell 260 Hz Q 1.1 · T +0 · N -1.44
4. Bell 3 kHz Q 0.9 · T +1.28 · N +0
5. High Shelf 11 kHz Q 1 · T +0.86 · N +1.2

### Mix Bus - Punchy  
*sursă general, Separation 64 %, Decay 38 ms*

1. Low Cut 22 Hz 18 dB/oct
2. Bell 58 Hz Q 1.2 · T +2.1 · N -0.6
3. Bell 260 Hz Q 1.3 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.55 kHz Q 1 · T +2.36 · N -0.3
5. Bell 7.8 kHz Q 1.2 · T +1 · N +0
6. High Shelf 11 kHz Q 1 · T +0.96 · N +1

### Mix Bus - Wide  
*sursă general, Separation 58 %, Decay 44 ms*

1. Low Cut 22 Hz 18 dB/oct
2. Low Cut 90 Hz 18 dB/oct · Side
3. Bell 58 Hz Q 1.1 · T +0.84 · N +0.4 · Mid
4. Bell 260 Hz Q 1.1 · T +0 · N -1.28
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Cinematic

### Mix Bus - Subtle  
*sursă general, Separation 36 %, Decay 74 ms*

1. Low Cut 20 Hz 18 dB/oct
2. Bell 55 Hz Q 1.1 · T +0.48 · N -0.3
3. Bell 250 Hz Q 0.9 · T +0 · N -0.72
4. Bell 3 kHz Q 0.9 · T +0 · N +0.48
5. High Shelf 12 kHz Q 1 · T +0.3 · N +0.96

### Mix Bus - Punchy  
*sursă general, Separation 50 %, Decay 64 ms*

1. Low Cut 20 Hz 18 dB/oct
2. Bell 55 Hz Q 1.2 · T +0.9 · N -0.6
3. Bell 250 Hz Q 1.1 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.55 kHz Q 1 · T +0.6 · N -0.3
5. Bell 7.8 kHz Q 1.2 · T +1 · N +0
6. High Shelf 12 kHz Q 1 · T +0.4 · N +0.8

### Mix Bus - Wide  
*sursă general, Separation 44 %, Decay 70 ms*

1. Low Cut 20 Hz 18 dB/oct
2. Low Cut 90 Hz 18 dB/oct · Side
3. Bell 55 Hz Q 1.1 · T +0.36 · N +0.4 · Mid
4. Bell 250 Hz Q 0.9 · T +0 · N -0.64
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## Romanian Music

### Mix Bus - Subtle  
*sursă general, Separation 42 %, Decay 50 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 90 Hz Q 1.1 · T +0.8 · N -0.3
3. Bell 300 Hz Q 1 · T +0 · N -1.44
4. Bell 2.8 kHz Q 0.9 · T +0.8 · N +0.96
5. High Shelf 10 kHz Q 1 · T +0.3 · N +0.96

### Mix Bus - Punchy  
*sursă general, Separation 56 %, Decay 40 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Bell 90 Hz Q 1.2 · T +1.5 · N -0.6
3. Bell 300 Hz Q 1.2 · T +0 · N -1 · dinamic Tonal: Compress, prag -22 dB, raport 2.5:1, plajă 3 dB
4. Bell 2.38 kHz Q 1 · T +1.7 · N -0.3
5. Bell 7.28 kHz Q 1.2 · T +1 · N +0
6. High Shelf 10 kHz Q 1 · T +0.4 · N +0.8

### Mix Bus - Wide  
*sursă general, Separation 50 %, Decay 46 ms*

1. Low Cut 24 Hz 18 dB/oct
2. Low Cut 110 Hz 18 dB/oct · Side
3. Bell 90 Hz Q 1.1 · T +0.6 · N +0.4 · Mid
4. Bell 300 Hz Q 1 · T +0 · N -1.28
5. Bell 2.6 kHz Q 0.9 · T +0.8 · N +1 · Side
6. High Shelf 9 kHz Q 1 · T +1.2 · N +1.5 · Side


## EDM

### Kick - Four on the Floor  
*sursă drums, Separation 80 %, Decay 22 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Bell 55 Hz Q 1.2 · T +0.5 · N +2
3. Bell 320 Hz Q 1.4 · T +0 · N -2.5
4. Bell 3.2 kHz Q 1 · T +2.5 · N +0
5. High Shelf 8 kHz Q 1 · T +1 · N +0

### Clap & Snare  
*sursă drums, Separation 78 %, Decay 24 ms*

1. Low Cut 150 Hz 18 dB/oct
2. Bell 220 Hz Q 1.2 · T +0 · N +1.2
3. Bell 700 Hz Q 2 · T +0 · N -1.5
4. Bell 3.8 kHz Q 0.9 · T +2 · N +0
5. High Shelf 10 kHz Q 1 · T +1.5 · N +0.6

### Hats & Percussion  
*sursă perc, Separation 85 %, Decay 16 ms*

1. Low Cut 500 Hz 24 dB/oct
2. Bell 3.5 kHz Q 1 · T +0 · N -1.5
3. High Shelf 9 kHz Q 1 · T +2 · N +0.5

### Offbeat Bass  
*sursă bass, Separation 70 %, Decay 40 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Bell 55 Hz Q 1 · T +0 · N +1.5
3. Bell 180 Hz Q 1.4 · T +0 · N -1.5
4. Bell 900 Hz Q 1.2 · T +1 · N +1
5. High Cut 8 kHz 18 dB/oct

### Pluck & Lead  
*sursă lead, Separation 75 %, Decay 28 ms*

1. Low Cut 150 Hz 24 dB/oct
2. Bell 350 Hz Q 1 · T +0 · N -1.5
3. Bell 2.8 kHz Q 1 · T +1.5 · N +1
4. High Shelf 10 kHz Q 1 · T +1 · N +0.8

### Pad & Atmosphere  
*sursă pad, Separation 52 %, Decay 90 ms*

1. Low Cut 120 Hz 18 dB/oct
2. Bell 300 Hz Q 0.9 · T +0 · N -2
3. Bell 1.5 kHz Q 0.8 · T +0 · N +0.8
4. High Shelf 9 kHz Q 1 · T +0 · N +1.5
5. Bell 4 kHz Q 0.9 · T +0 · N +1.2 · Side

### Vocal Topline  
*sursă vocals, Separation 62 %, Decay 50 ms*

1. Low Cut 90 Hz 18 dB/oct
2. Bell 250 Hz Q 1.2 · T +0 · N -1.5
3. Bell 3.2 kHz Q 1 · T +1.2 · N +1.5
4. Bell 6.5 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 4 dB
5. High Shelf 12 kHz Q 1 · T +0 · N +1.5


## Techno & Bass

### Kick - Rumble  
*sursă drums, Separation 78 %, Decay 28 ms*

1. Low Cut 24 Hz 24 dB/oct
2. Bell 48 Hz Q 1 · T +0.5 · N +2.2
3. Bell 280 Hz Q 1.4 · T +0 · N -2
4. Bell 2.8 kHz Q 1 · T +2 · N +0
5. High Shelf 8 kHz Q 1 · T +0.5 · N +0

### Kick - Hard Techno  
*sursă drums, Separation 84 %, Decay 20 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Bell 60 Hz Q 1.2 · T +0.5 · N +1.6
3. Bell 350 Hz Q 1.4 · T +0 · N -2.5
4. Bell 3.5 kHz Q 1 · T +3 · N +0
5. High Shelf 8 kHz Q 1 · T +1.5 · N +0

### Reese Bass  
*sursă bass, Separation 62 %, Decay 70 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Bell 50 Hz Q 1 · T +0 · N +1.2
3. Bell 220 Hz Q 1.4 · T +0 · N -2
4. Bell 900 Hz Q 1 · T +0.5 · N +1
5. Bell 2.2 kHz Q 1.2 · T +0 · N -1.5
6. Low Cut 120 Hz 18 dB/oct · Side
7. High Cut 9 kHz 18 dB/oct

### Sub Bass  
*sursă bass, Separation 58 %, Decay 80 ms*

1. Low Cut 24 Hz 36 dB/oct
2. Bell 45 Hz Q 0.9 · T +0 · N +1
3. Bell 140 Hz Q 1.3 · T +0 · N -1.5
4. High Cut 500 Hz 24 dB/oct
5. Low Cut 100 Hz 18 dB/oct · Side

### Percussion Loop  
*sursă perc, Separation 82 %, Decay 18 ms*

1. Low Cut 250 Hz 18 dB/oct
2. Bell 900 Hz Q 1 · T +0 · N -1
3. Bell 5 kHz Q 1 · T +2 · N +0
4. High Shelf 11 kHz Q 1 · T +1.5 · N +0

### Stab & Chord  
*sursă lead, Separation 72 %, Decay 34 ms*

1. Low Cut 180 Hz 24 dB/oct
2. Bell 400 Hz Q 1 · T +0 · N -2
3. Bell 2.2 kHz Q 1 · T +1.2 · N +1
4. High Shelf 9 kHz Q 1 · T +0.8 · N +0.8

### Atmosphere  
*sursă pad, Separation 50 %, Decay 100 ms*

1. Low Cut 140 Hz 18 dB/oct
2. Bell 350 Hz Q 0.9 · T +0 · N -2
3. Bell 1.2 kHz Q 0.8 · T +0 · N +0.6
4. High Shelf 8 kHz Q 1 · T +0 · N +1.2
5. Bell 3.5 kHz Q 0.9 · T +0 · N +1.5 · Side


## Drum & Bass

### Kick  
*sursă drums, Separation 80 %, Decay 20 ms*

1. Low Cut 32 Hz 24 dB/oct
2. Bell 60 Hz Q 1.2 · T +0.5 · N +1.8
3. Bell 300 Hz Q 1.4 · T +0 · N -2.5
4. Bell 3 kHz Q 1 · T +2.5 · N +0
5. High Shelf 8 kHz Q 1 · T +1 · N +0

### Snare - Punchy  
*sursă drums, Separation 82 %, Decay 22 ms*

1. Low Cut 160 Hz 18 dB/oct
2. Bell 200 Hz Q 1.2 · T +0 · N +1
3. Bell 650 Hz Q 2 · T +0 · N -2
4. Bell 4.2 kHz Q 0.9 · T +2.5 · N +0
5. High Shelf 10 kHz Q 1 · T +2 · N +0.6

### Breakbeat Bus  
*sursă drums, Separation 74 %, Decay 26 ms*

1. Low Cut 35 Hz 18 dB/oct
2. Bell 65 Hz Q 1.1 · T +1.5 · N -0.5
3. Bell 320 Hz Q 1.2 · T +0 · N -1.5 · dinamic Tonal: Compress, prag -24 dB, raport 2.5:1, plajă 2.5 dB
4. Bell 3.8 kHz Q 0.9 · T +2 · N +0
5. High Shelf 10 kHz Q 1 · T +1.5 · N +0

### Reese Bass  
*sursă bass, Separation 60 %, Decay 70 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Bell 52 Hz Q 1 · T +0 · N +1.2
3. Bell 200 Hz Q 1.4 · T +0 · N -2
4. Bell 1 kHz Q 1 · T +0.6 · N +1.2
5. Bell 2.5 kHz Q 1.2 · T +0 · N -1.5
6. Low Cut 120 Hz 18 dB/oct · Side
7. High Cut 10 kHz 18 dB/oct

### Sub  
*sursă bass, Separation 56 %, Decay 80 ms*

1. Low Cut 26 Hz 36 dB/oct
2. Bell 48 Hz Q 0.9 · T +0 · N +1
3. Bell 150 Hz Q 1.3 · T +0 · N -1.5
4. High Cut 400 Hz 24 dB/oct
5. Low Cut 100 Hz 18 dB/oct · Side

### Neuro Bass  
*sursă bass, Separation 66 %, Decay 50 ms*

1. Low Cut 35 Hz 24 dB/oct
2. Bell 60 Hz Q 1 · T +0 · N +0.8
3. Bell 260 Hz Q 1.4 · T +0 · N -2
4. Bell 1.4 kHz Q 1.2 · T +0.8 · N +1.5 · dinamic Tonal: Compress, prag -26 dB, raport 3:1, plajă 3 dB
5. Bell 3.8 kHz Q 1.4 · T +0 · N -2
6. High Cut 12 kHz 18 dB/oct

### Pad & Atmosphere  
*sursă pad, Separation 50 %, Decay 95 ms*

1. Low Cut 130 Hz 18 dB/oct
2. Bell 320 Hz Q 0.9 · T +0 · N -2
3. Bell 1.3 kHz Q 0.8 · T +0 · N +0.7
4. High Shelf 9 kHz Q 1 · T +0 · N +1.4
5. Bell 3.8 kHz Q 0.9 · T +0 · N +1.3 · Side


## Dubstep & Future Bass

### Growl Bass  
*sursă bass, Separation 62 %, Decay 55 ms*

1. Low Cut 32 Hz 24 dB/oct
2. Bell 70 Hz Q 1 · T +0 · N +0.8
3. Bell 250 Hz Q 1.4 · T +0 · N -2.5
4. Bell 1.1 kHz Q 1.1 · T +1 · N +1.5
5. Bell 4 kHz Q 1.4 · T +0 · N -2 · dinamic Tonal: Compress, prag -24 dB, raport 3:1, plajă 3 dB
6. High Cut 13 kHz 18 dB/oct

### Sub  
*sursă bass, Separation 56 %, Decay 85 ms*

1. Low Cut 24 Hz 36 dB/oct
2. Bell 42 Hz Q 0.9 · T +0 · N +1
3. Bell 130 Hz Q 1.3 · T +0 · N -1.5
4. High Cut 350 Hz 24 dB/oct
5. Low Cut 100 Hz 18 dB/oct · Side

### Supersaw Lead  
*sursă lead, Separation 68 %, Decay 40 ms*

1. Low Cut 180 Hz 24 dB/oct
2. Bell 400 Hz Q 1 · T +0 · N -2
3. Bell 3 kHz Q 1 · T +1 · N +1.2
4. High Shelf 11 kHz Q 1 · T +1.2 · N +1.5

### Vocal Chop  
*sursă vocals, Separation 66 %, Decay 38 ms*

1. Low Cut 150 Hz 18 dB/oct
2. Bell 300 Hz Q 1.2 · T +0 · N -2
3. Bell 3.5 kHz Q 1 · T +1.5 · N +1.5
4. Bell 7 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 5 dB
5. High Shelf 13 kHz Q 1 · T +0 · N +2

### Snare & Clap  
*sursă drums, Separation 80 %, Decay 22 ms*

1. Low Cut 170 Hz 18 dB/oct
2. Bell 230 Hz Q 1.2 · T +0 · N +1
3. Bell 800 Hz Q 2 · T +0 · N -2
4. Bell 4 kHz Q 0.9 · T +2.5 · N +0
5. High Shelf 10 kHz Q 1 · T +2 · N +0.6

### Kick  
*sursă drums, Separation 78 %, Decay 24 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Bell 52 Hz Q 1.2 · T +0.5 · N +1.8
3. Bell 330 Hz Q 1.4 · T +0 · N -2.5
4. Bell 3 kHz Q 1 · T +2.5 · N +0
5. High Shelf 8 kHz Q 1 · T +1 · N +0

### Chord & Pluck  
*sursă pad, Separation 56 %, Decay 70 ms*

1. Low Cut 160 Hz 18 dB/oct
2. Bell 320 Hz Q 0.9 · T +0 · N -2
3. Bell 1.8 kHz Q 0.8 · T +0 · N +1
4. High Shelf 10 kHz Q 1 · T +0 · N +1.8
5. Bell 4.5 kHz Q 0.9 · T +0 · N +1.5 · Side


## Trance

### Kick  
*sursă drums, Separation 80 %, Decay 22 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Bell 58 Hz Q 1.2 · T +0.5 · N +2
3. Bell 310 Hz Q 1.4 · T +0 · N -2.5
4. Bell 3.3 kHz Q 1 · T +2.5 · N +0
5. High Shelf 8 kHz Q 1 · T +1.2 · N +0

### Rolling Bass  
*sursă bass, Separation 68 %, Decay 38 ms*

1. Low Cut 32 Hz 24 dB/oct
2. Bell 58 Hz Q 1 · T +0 · N +1.2
3. Bell 200 Hz Q 1.4 · T +0 · N -1.5
4. Bell 1 kHz Q 1.2 · T +0.8 · N +1
5. High Cut 6 kHz 18 dB/oct

### Supersaw Lead  
*sursă lead, Separation 70 %, Decay 36 ms*

1. Low Cut 200 Hz 24 dB/oct
2. Bell 400 Hz Q 1 · T +0 · N -2
3. Bell 3.5 kHz Q 1 · T +1 · N +1.2
4. High Shelf 12 kHz Q 1 · T +1.2 · N +1.5

### Pluck  
*sursă lead, Separation 76 %, Decay 26 ms*

1. Low Cut 180 Hz 24 dB/oct
2. Bell 350 Hz Q 1 · T +0 · N -1.5
3. Bell 3 kHz Q 1 · T +2 · N +1
4. High Shelf 10 kHz Q 1 · T +1 · N +0.8

### Pad & Strings  
*sursă pad, Separation 50 %, Decay 95 ms*

1. Low Cut 130 Hz 18 dB/oct
2. Bell 300 Hz Q 0.9 · T +0 · N -2
3. Bell 1.6 kHz Q 0.8 · T +0 · N +0.8
4. High Shelf 10 kHz Q 1 · T +0 · N +1.5
5. Bell 4.2 kHz Q 0.9 · T +0 · N +1.4 · Side

### Vocal  
*sursă vocals, Separation 60 %, Decay 52 ms*

1. Low Cut 100 Hz 18 dB/oct
2. Bell 260 Hz Q 1.2 · T +0 · N -1.5
3. Bell 3.4 kHz Q 1 · T +1 · N +1.6
4. Bell 6.8 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 4 dB
5. High Shelf 13 kHz Q 1 · T +0 · N +1.8

### Hats & Percussion  
*sursă perc, Separation 84 %, Decay 16 ms*

1. Low Cut 600 Hz 24 dB/oct
2. Bell 4 kHz Q 1 · T +0 · N -1.5
3. High Shelf 10 kHz Q 1 · T +2 · N +0.5


## Afro & Amapiano

### Log Drum  
*sursă perc, Separation 76 %, Decay 34 ms*

1. Low Cut 50 Hz 18 dB/oct
2. Bell 95 Hz Q 1.1 · T +0.5 · N +1.5
3. Bell 260 Hz Q 1.4 · T +0 · N -2
4. Bell 1.2 kHz Q 1.2 · T +1.5 · N +0.8
5. High Cut 9 kHz 18 dB/oct

### Kick  
*sursă drums, Separation 76 %, Decay 26 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Bell 52 Hz Q 1.2 · T +0.5 · N +1.8
3. Bell 300 Hz Q 1.4 · T +0 · N -2
4. Bell 2.8 kHz Q 1 · T +2 · N +0
5. High Shelf 8 kHz Q 1 · T +0.8 · N +0

### Amapiano Bass  
*sursă bass, Separation 64 %, Decay 60 ms*

1. Low Cut 26 Hz 24 dB/oct
2. Bell 50 Hz Q 1 · T +0 · N +1.4
3. Bell 160 Hz Q 1.4 · T +0 · N -1.5
4. Bell 800 Hz Q 1.1 · T +0.8 · N +1
5. High Cut 6 kHz 18 dB/oct
6. Low Cut 90 Hz 18 dB/oct · Side

### Shaker & Percussion  
*sursă perc, Separation 84 %, Decay 16 ms*

1. Low Cut 700 Hz 24 dB/oct
2. Bell 4.5 kHz Q 1 · T +0 · N -1
3. High Shelf 10 kHz Q 1 · T +2 · N +0.5

### Keys & Piano  
*sursă piano, Separation 58 %, Decay 60 ms*

1. Low Cut 100 Hz 18 dB/oct
2. Bell 300 Hz Q 1.1 · T +0 · N -1.5
3. Bell 1 kHz Q 1 · T +0 · N +0.8
4. Bell 3 kHz Q 1 · T +0.8 · N +1
5. High Shelf 10 kHz Q 1 · T +0 · N +1

### Vocal  
*sursă vocals, Separation 60 %, Decay 55 ms*

1. Low Cut 100 Hz 18 dB/oct
2. Bell 260 Hz Q 1.2 · T +0 · N -1.2
3. Bell 3 kHz Q 1 · T +1 · N +1.4
4. Bell 7 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 3.5 dB
5. High Shelf 11 kHz Q 1 · T +0 · N +1.4

### Percussion Bus  
*sursă perc, Separation 80 %, Decay 20 ms*

1. Low Cut 280 Hz 18 dB/oct
2. Bell 950 Hz Q 1 · T +0 · N -1
3. Bell 5 kHz Q 1 · T +1.8 · N +0
4. High Shelf 10 kHz Q 1 · T +1.4 · N +0


## Hip-Hop & Trap

### Kick  
*sursă drums, Separation 80 %, Decay 22 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Bell 58 Hz Q 1.2 · T +0.5 · N +1.8
3. Bell 330 Hz Q 1.4 · T +0 · N -2.5
4. Bell 3 kHz Q 1 · T +2 · N +0
5. High Shelf 8 kHz Q 1 · T +0.8 · N +0

### Snare & Clap  
*sursă drums, Separation 80 %, Decay 22 ms*

1. Low Cut 160 Hz 18 dB/oct
2. Bell 200 Hz Q 1.2 · T +0 · N +1
3. Bell 700 Hz Q 2 · T +0 · N -1.5
4. Bell 3.6 kHz Q 0.9 · T +2.5 · N +0
5. High Shelf 10 kHz Q 1 · T +1.5 · N +0.6

### Hi-Hats  
*sursă perc, Separation 86 %, Decay 14 ms*

1. Low Cut 600 Hz 24 dB/oct
2. Bell 4 kHz Q 1 · T +0 · N -2
3. High Shelf 10 kHz Q 1 · T +2 · N +0.5

### Rap Vocal - Lead  
*sursă vocals, Separation 62 %, Decay 48 ms*

1. Low Cut 90 Hz 18 dB/oct
2. Bell 250 Hz Q 1.2 · T +0 · N -2
3. Bell 3 kHz Q 1 · T +1.2 · N +1.8
4. Bell 6.8 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 5 dB
5. High Shelf 12 kHz Q 1 · T +0 · N +1.8

### Rap Vocal - Double & Ad-libs  
*sursă vocals, Separation 64 %, Decay 44 ms*

1. Low Cut 140 Hz 18 dB/oct
2. Bell 320 Hz Q 1.2 · T +0 · N -2
3. Bell 4 kHz Q 1 · T +1.5 · N +1.5
4. Bell 7 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 4 dB
5. High Shelf 13 kHz Q 1 · T +0 · N +2

### Sample & Keys  
*sursă piano, Separation 58 %, Decay 60 ms*

1. Low Cut 120 Hz 18 dB/oct
2. Bell 300 Hz Q 1.1 · T +0 · N -2
3. Bell 1 kHz Q 1 · T +0 · N +1
4. Bell 3 kHz Q 1 · T +0.5 · N +0.8
5. High Shelf 9 kHz Q 1 · T +0 · N +0.6

### Drum Bus  
*sursă drums, Separation 72 %, Decay 28 ms*

1. Low Cut 30 Hz 18 dB/oct
2. Bell 60 Hz Q 1.1 · T +1.6 · N -0.5
3. Bell 320 Hz Q 1.2 · T +0 · N -1.5 · dinamic Tonal: Compress, prag -24 dB, raport 2.5:1, plajă 2.5 dB
4. Bell 3.5 kHz Q 0.9 · T +1.8 · N +0
5. High Shelf 10 kHz Q 1 · T +1.2 · N +0


## R&B & Soul

### Lead Vocal  
*sursă vocals, Separation 56 %, Decay 60 ms*

1. Low Cut 85 Hz 18 dB/oct
2. Bell 240 Hz Q 1.2 · T +0 · N -1.2
3. Bell 2.8 kHz Q 1 · T +0.6 · N +1.5
4. Bell 6.5 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 3.5 dB
5. High Shelf 11 kHz Q 1 · T +0 · N +1.8

### Backing Vocals  
*sursă vocals, Separation 50 %, Decay 65 ms*

1. Low Cut 160 Hz 18 dB/oct
2. Bell 320 Hz Q 1.2 · T +0 · N -2
3. Bell 3.5 kHz Q 1 · T +0.5 · N +1.2
4. Bell 7 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 3 dB
5. High Shelf 12 kHz Q 1 · T +0 · N +2

### Rhodes & Keys  
*sursă piano, Separation 55 %, Decay 65 ms*

1. Low Cut 90 Hz 18 dB/oct
2. Bell 300 Hz Q 1.1 · T +0 · N -1.5
3. Bell 800 Hz Q 1 · T +0 · N +0.8
4. Bell 3 kHz Q 1 · T +0.5 · N +1
5. High Shelf 9 kHz Q 1 · T +0 · N +0.8

### Electric Bass  
*sursă bass, Separation 64 %, Decay 50 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Bell 70 Hz Q 1 · T +0 · N +1.2
3. Bell 220 Hz Q 1.4 · T +0 · N -1.2
4. Bell 800 Hz Q 1.2 · T +0.8 · N +1.2
5. High Cut 7 kHz 18 dB/oct

### Soul Drums  
*sursă drums, Separation 62 %, Decay 38 ms*

1. Low Cut 35 Hz 18 dB/oct
2. Bell 70 Hz Q 1.1 · T +1.2 · N -0.5
3. Bell 350 Hz Q 1.2 · T +0 · N -1.2
4. Bell 3 kHz Q 0.9 · T +1.2 · N +0
5. High Shelf 10 kHz Q 1 · T +0.8 · N +0

### Synth Bass  
*sursă bass, Separation 62 %, Decay 55 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Bell 55 Hz Q 1 · T +0 · N +1.4
3. Bell 200 Hz Q 1.4 · T +0 · N -1.5
4. Bell 700 Hz Q 1.2 · T +0.6 · N +1
5. High Cut 6 kHz 18 dB/oct

### Strings & Pads  
*sursă pad, Separation 48 %, Decay 90 ms*

1. Low Cut 120 Hz 18 dB/oct
2. Bell 300 Hz Q 0.9 · T +0 · N -1.5
3. Bell 1.4 kHz Q 0.8 · T +0 · N +0.8
4. High Shelf 9 kHz Q 1 · T +0 · N +1.2
5. Bell 4 kHz Q 0.9 · T +0 · N +1 · Side


## Pop

### Lead Vocal  
*sursă vocals, Separation 60 %, Decay 50 ms*

1. Low Cut 85 Hz 18 dB/oct
2. Bell 260 Hz Q 1.2 · T +0 · N -1.5
3. Bell 3.5 kHz Q 1 · T +1.2 · N +1.6
4. Bell 7 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 4.5 dB
5. High Shelf 12.5 kHz Q 1 · T +0 · N +2

### Backing Vocals  
*sursă vocals, Separation 52 %, Decay 58 ms*

1. Low Cut 150 Hz 18 dB/oct
2. Bell 320 Hz Q 1.2 · T +0 · N -2
3. Bell 3.8 kHz Q 1 · T +0.8 · N +1.2
4. Bell 7.2 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 3.5 dB
5. High Shelf 13 kHz Q 1 · T +0 · N +2

### Drum Kit  
*sursă drums, Separation 68 %, Decay 30 ms*

1. Low Cut 32 Hz 18 dB/oct
2. Bell 65 Hz Q 1.1 · T +1.5 · N -0.5
3. Bell 330 Hz Q 1.2 · T +0 · N -1.5 · dinamic Tonal: Compress, prag -24 dB, raport 2.5:1, plajă 2.5 dB
4. Bell 3.6 kHz Q 0.9 · T +1.8 · N +0
5. High Shelf 10 kHz Q 1 · T +1.4 · N +0

### Bass  
*sursă bass, Separation 66 %, Decay 42 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Bell 62 Hz Q 1 · T +0 · N +1.3
3. Bell 200 Hz Q 1.4 · T +0 · N -1.5
4. Bell 900 Hz Q 1.2 · T +1 · N +1
5. High Cut 7 kHz 18 dB/oct

### Synth & Keys  
*sursă lead, Separation 64 %, Decay 45 ms*

1. Low Cut 130 Hz 24 dB/oct
2. Bell 330 Hz Q 1 · T +0 · N -1.5
3. Bell 3 kHz Q 1 · T +1 · N +1.2
4. High Shelf 11 kHz Q 1 · T +1 · N +1.2

### Acoustic Guitar  
*sursă acoustic, Separation 58 %, Decay 52 ms*

1. Low Cut 95 Hz 18 dB/oct
2. Bell 110 Hz Q 1 · T +0 · N -1.5
3. Bell 260 Hz Q 1.2 · T +0 · N -1.5
4. Bell 3.2 kHz Q 1 · T +1.5 · N +1.2
5. High Shelf 11 kHz Q 1 · T +1 · N +0.6

### Piano  
*sursă piano, Separation 54 %, Decay 60 ms*

1. Low Cut 80 Hz 18 dB/oct
2. Bell 280 Hz Q 1.1 · T +0 · N -1.5
3. Bell 900 Hz Q 1 · T +0 · N +0.8
4. Bell 3.2 kHz Q 1 · T +0.8 · N +1
5. High Shelf 10 kHz Q 1 · T +0 · N +1


## Reggaeton & Latin

### Dembow Drums  
*sursă drums, Separation 78 %, Decay 24 ms*

1. Low Cut 32 Hz 18 dB/oct
2. Bell 58 Hz Q 1.1 · T +1.8 · N -0.5
3. Bell 300 Hz Q 1.2 · T +0 · N -1.5 · dinamic Tonal: Compress, prag -24 dB, raport 2.5:1, plajă 2.5 dB
4. Bell 3.2 kHz Q 0.9 · T +2 · N +0
5. High Shelf 10 kHz Q 1 · T +1.2 · N +0

### Kick  
*sursă drums, Separation 78 %, Decay 22 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Bell 52 Hz Q 1.2 · T +0.5 · N +2
3. Bell 310 Hz Q 1.4 · T +0 · N -2.5
4. Bell 3 kHz Q 1 · T +2.2 · N +0
5. High Shelf 8 kHz Q 1 · T +0.8 · N +0

### Snare & Rim  
*sursă drums, Separation 80 %, Decay 22 ms*

1. Low Cut 170 Hz 18 dB/oct
2. Bell 210 Hz Q 1.2 · T +0 · N +1
3. Bell 720 Hz Q 2 · T +0 · N -1.5
4. Bell 4 kHz Q 0.9 · T +2.5 · N +0
5. High Shelf 10 kHz Q 1 · T +1.5 · N +0.6

### Latin Percussion  
*sursă perc, Separation 78 %, Decay 20 ms*

1. Low Cut 260 Hz 18 dB/oct
2. Bell 850 Hz Q 1 · T +0 · N -1
3. Bell 4.8 kHz Q 1 · T +2 · N +0
4. High Shelf 11 kHz Q 1 · T +1.5 · N +0

### Vocal  
*sursă vocals, Separation 62 %, Decay 48 ms*

1. Low Cut 95 Hz 18 dB/oct
2. Bell 260 Hz Q 1.2 · T +0 · N -1.5
3. Bell 3.2 kHz Q 1 · T +1.2 · N +1.6
4. Bell 6.8 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 4.5 dB
5. High Shelf 12 kHz Q 1 · T +0 · N +1.8

### Spanish Guitar  
*sursă acoustic, Separation 56 %, Decay 50 ms*

1. Low Cut 100 Hz 18 dB/oct
2. Bell 120 Hz Q 1 · T +0 · N -1.5
3. Bell 280 Hz Q 1.2 · T +0 · N -1.5
4. Bell 3.4 kHz Q 1 · T +1.2 · N +1.2
5. High Shelf 11 kHz Q 1 · T +1.2 · N +0.6

### Synth & Pluck  
*sursă lead, Separation 66 %, Decay 38 ms*

1. Low Cut 160 Hz 24 dB/oct
2. Bell 380 Hz Q 1 · T +0 · N -1.5
3. Bell 3 kHz Q 1 · T +1.5 · N +1
4. High Shelf 10 kHz Q 1 · T +1 · N +1


## Rock & Metal

### Kick  
*sursă drums, Separation 76 %, Decay 26 ms*

1. Low Cut 35 Hz 24 dB/oct
2. Bell 80 Hz Q 1.4 · T +0.5 · N +1.5
3. Bell 380 Hz Q 1.4 · T +0 · N -3
4. Bell 4 kHz Q 1 · T +2.5 · N +0
5. High Shelf 8 kHz Q 1 · T +1 · N +0

### Snare  
*sursă drums, Separation 76 %, Decay 26 ms*

1. Low Cut 120 Hz 18 dB/oct
2. Bell 190 Hz Q 1.2 · T +0 · N +1.5
3. Bell 850 Hz Q 2 · T +0 · N -2
4. Bell 3.6 kHz Q 0.9 · T +2 · N +0
5. High Shelf 10 kHz Q 1 · T +1.5 · N +0.6

### Toms & Overheads  
*sursă drums, Separation 66 %, Decay 34 ms*

1. Low Cut 70 Hz 18 dB/oct
2. Bell 120 Hz Q 1.1 · T +0.5 · N +1.2
3. Bell 400 Hz Q 1.4 · T +0 · N -2
4. Bell 4.5 kHz Q 0.9 · T +1.5 · N +0.5
5. High Shelf 11 kHz Q 1 · T +1.5 · N +1

### Bass Guitar  
*sursă bass, Separation 66 %, Decay 40 ms*

1. Low Cut 35 Hz 24 dB/oct
2. Bell 90 Hz Q 1 · T +0 · N +1.5
3. Bell 250 Hz Q 1.4 · T +0 · N -2
4. Bell 1.1 kHz Q 1.2 · T +1.2 · N +1.2
5. High Cut 5 kHz 18 dB/oct

### Rhythm Guitar - Crunch  
*sursă dist, Separation 68 %, Decay 34 ms*

1. Low Cut 85 Hz 24 dB/oct
2. Bell 300 Hz Q 1 · T +0 · N -2
3. Bell 800 Hz Q 1 · T +0 · N +1.2
4. Bell 2.8 kHz Q 1 · T +1.5 · N -0.5
5. Bell 6.2 kHz Q 1.6 · T +0 · N -2 · dinamic Tonal: Compress, prag -26 dB, raport 3:1, plajă 3 dB
6. High Cut 9 kHz 18 dB/oct

### Rhythm Guitar - High Gain  
*sursă dist, Separation 72 %, Decay 28 ms*

1. Low Cut 95 Hz 24 dB/oct
2. Bell 320 Hz Q 1 · T +0 · N -2.5
3. Bell 700 Hz Q 1 · T +0 · N +1.5
4. Bell 2.5 kHz Q 1 · T +1.2 · N -1
5. Bell 5.8 kHz Q 1.6 · T +0 · N -3 · dinamic Tonal: Compress, prag -26 dB, raport 3:1, plajă 3 dB
6. High Cut 8 kHz 18 dB/oct

### Lead Guitar  
*sursă dist, Separation 62 %, Decay 40 ms*

1. Low Cut 110 Hz 24 dB/oct
2. Bell 350 Hz Q 1 · T +0 · N -2
3. Bell 900 Hz Q 1 · T +0 · N +1.5
4. Bell 3.2 kHz Q 1 · T +1.5 · N +0.5
5. Bell 6.5 kHz Q 1.6 · T +0 · N -2 · dinamic Tonal: Compress, prag -26 dB, raport 3:1, plajă 3 dB
6. High Cut 9.5 kHz 18 dB/oct

### Vocal  
*sursă vocals, Separation 62 %, Decay 48 ms*

1. Low Cut 100 Hz 18 dB/oct
2. Bell 280 Hz Q 1.2 · T +0 · N -1.5
3. Bell 3.5 kHz Q 1 · T +1.2 · N +1.6
4. Bell 6.5 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 4.5 dB
5. High Shelf 11 kHz Q 1 · T +0 · N +1.5


## Acoustic & Jazz

### Acoustic Guitar - Strummed  
*sursă acoustic, Separation 52 %, Decay 55 ms*

1. Low Cut 90 Hz 18 dB/oct
2. Bell 110 Hz Q 1 · T +0 · N -1.8
3. Bell 250 Hz Q 1.2 · T +0 · N -1.5
4. Bell 3 kHz Q 1 · T +1.5 · N +1.2
5. High Shelf 11 kHz Q 1 · T +1 · N +0.6

### Acoustic Guitar - Fingerstyle  
*sursă acoustic, Separation 46 %, Decay 62 ms*

1. Low Cut 80 Hz 18 dB/oct
2. Bell 100 Hz Q 1 · T +0 · N -1.2
3. Bell 240 Hz Q 1.2 · T +0 · N -1
4. Bell 3.2 kHz Q 1 · T +1.2 · N +1
5. High Shelf 12 kHz Q 1 · T +1.2 · N +0.6

### Upright Bass  
*sursă bass, Separation 48 %, Decay 62 ms*

1. Low Cut 35 Hz 24 dB/oct
2. Bell 90 Hz Q 1 · T +0 · N +1.2
3. Bell 250 Hz Q 1.4 · T +0 · N -1.5
4. Bell 800 Hz Q 1.2 · T +0.8 · N +1.2
5. High Cut 5 kHz 18 dB/oct

### Piano  
*sursă piano, Separation 46 %, Decay 68 ms*

1. Low Cut 70 Hz 18 dB/oct
2. Bell 280 Hz Q 1.1 · T +0 · N -1.2
3. Bell 900 Hz Q 1 · T +0 · N +0.6
4. Bell 3 kHz Q 1 · T +0.6 · N +0.8
5. High Shelf 11 kHz Q 1 · T +0 · N +1

### Vocal - Natural  
*sursă vocals, Separation 50 %, Decay 60 ms*

1. Low Cut 80 Hz 18 dB/oct
2. Bell 240 Hz Q 1.2 · T +0 · N -1.2
3. Bell 3 kHz Q 1 · T +0.6 · N +1.2
4. Bell 6.5 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 3 dB
5. High Shelf 12 kHz Q 1 · T +0 · N +1.5

### Drum Kit - Brushes & Room  
*sursă drums, Separation 52 %, Decay 50 ms*

1. Low Cut 40 Hz 18 dB/oct
2. Bell 90 Hz Q 1.1 · T +0.8 · N -0.5
3. Bell 350 Hz Q 1.2 · T +0 · N -1.2
4. Bell 3.5 kHz Q 0.9 · T +0.8 · N +0
5. High Shelf 10 kHz Q 1 · T +1.5 · N +0

### Horns & Sax  
*sursă horn, Separation 56 %, Decay 55 ms*

1. Low Cut 120 Hz 18 dB/oct
2. Bell 320 Hz Q 0.9 · T +0 · N -1.5
3. Bell 1.1 kHz Q 0.8 · T +0 · N +0.8
4. Bell 3.2 kHz Q 0.9 · T +0.6 · N +0.8
5. High Shelf 10 kHz Q 1 · T +0 · N +1


## Lo-fi & Chill

### Dusty Drums  
*sursă drums, Separation 58 %, Decay 55 ms*

1. Low Cut 45 Hz 18 dB/oct
2. Bell 80 Hz Q 1 · T +1 · N +1
3. Bell 400 Hz Q 1.2 · T +0 · N -1.5
4. Bell 3 kHz Q 1 · T +0.8 · N +0
5. High Shelf 7 kHz Q 1 · T -1.5 · N -2
6. High Cut 11 kHz 12 dB/oct

### Rhodes & Keys  
*sursă piano, Separation 50 %, Decay 70 ms*

1. Low Cut 90 Hz 18 dB/oct
2. Bell 300 Hz Q 1.1 · T +0 · N -1.5
3. Bell 900 Hz Q 0.9 · T +0 · N +1
4. High Shelf 6 kHz Q 1 · T +0 · N -1.5
5. High Cut 12 kHz 12 dB/oct

### Warm Bass  
*sursă bass, Separation 56 %, Decay 62 ms*

1. Low Cut 32 Hz 24 dB/oct
2. Bell 65 Hz Q 1 · T +0 · N +1.4
3. Bell 210 Hz Q 1.4 · T +0 · N -1.2
4. Bell 700 Hz Q 1.2 · T +0.5 · N +1
5. High Cut 4.5 kHz 18 dB/oct

### Vocal Sample  
*sursă vocals, Separation 54 %, Decay 60 ms*

1. Low Cut 150 Hz 18 dB/oct
2. Bell 400 Hz Q 1 · T +0 · N -1.5
3. Bell 1.6 kHz Q 1 · T +0 · N +1.2
4. High Cut 9 kHz 18 dB/oct

### Jazz Guitar  
*sursă acoustic, Separation 50 %, Decay 62 ms*

1. Low Cut 100 Hz 18 dB/oct
2. Bell 120 Hz Q 1 · T +0 · N -1.5
3. Bell 300 Hz Q 1.2 · T +0 · N -1.2
4. Bell 2.4 kHz Q 1 · T +0.6 · N +1.2
5. High Shelf 8 kHz Q 1 · T +0.6 · N +0.6

### Vinyl Texture Tame  
*sursă general, Separation 40 %, Decay 60 ms*

1. Low Cut 35 Hz 12 dB/oct
2. Bell 4.5 kHz Q 0.9 · T +0 · N -1.2
3. High Shelf 9 kHz Q 1 · T +0 · N -1.5


## Synthwave

### Gated Snare  
*sursă drums, Separation 80 %, Decay 24 ms*

1. Low Cut 150 Hz 18 dB/oct
2. Bell 200 Hz Q 1.2 · T +0 · N +1.5
3. Bell 800 Hz Q 2 · T +0 · N -1.5
4. Bell 3.5 kHz Q 0.9 · T +2.5 · N +0
5. High Shelf 10 kHz Q 1 · T +2 · N +0.6

### Drums  
*sursă drums, Separation 72 %, Decay 28 ms*

1. Low Cut 32 Hz 18 dB/oct
2. Bell 60 Hz Q 1.1 · T +1.5 · N -0.5
3. Bell 320 Hz Q 1.2 · T +0 · N -1.5 · dinamic Tonal: Compress, prag -24 dB, raport 2.5:1, plajă 2.5 dB
4. Bell 3.5 kHz Q 0.9 · T +1.8 · N +0
5. High Shelf 10 kHz Q 1 · T +1.5 · N +0

### Arp Bass  
*sursă bass, Separation 66 %, Decay 40 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Bell 58 Hz Q 1 · T +0 · N +1.4
3. Bell 200 Hz Q 1.4 · T +0 · N -1.5
4. Bell 1 kHz Q 1.2 · T +1 · N +1
5. High Cut 7 kHz 18 dB/oct

### Lead Synth  
*sursă lead, Separation 70 %, Decay 40 ms*

1. Low Cut 170 Hz 24 dB/oct
2. Bell 380 Hz Q 1 · T +0 · N -1.5
3. Bell 3 kHz Q 1 · T +1.2 · N +1.2
4. High Shelf 11 kHz Q 1 · T +1 · N +1.2

### Pad  
*sursă pad, Separation 50 %, Decay 100 ms*

1. Low Cut 120 Hz 18 dB/oct
2. Bell 300 Hz Q 0.9 · T +0 · N -2
3. Bell 1.4 kHz Q 0.8 · T +0 · N +0.8
4. High Shelf 9 kHz Q 1 · T +0 · N +1.6
5. Bell 4 kHz Q 0.9 · T +0 · N +1.5 · Side

### Retro Vocal  
*sursă vocals, Separation 56 %, Decay 55 ms*

1. Low Cut 120 Hz 18 dB/oct
2. Bell 280 Hz Q 1.2 · T +0 · N -1.5
3. Bell 3 kHz Q 1 · T +0.8 · N +1.5
4. Bell 6.5 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 3.5 dB
5. High Shelf 12 kHz Q 1 · T +0 · N +1.8


## Cinematic

### Strings Section  
*sursă strings, Separation 40 %, Decay 85 ms*

1. Low Cut 80 Hz 18 dB/oct
2. Bell 300 Hz Q 0.9 · T +0 · N -1.5
3. Bell 1 kHz Q 0.8 · T +0 · N +0.8
4. Bell 3 kHz Q 0.9 · T +0 · N +1
5. High Shelf 11 kHz Q 1 · T +0 · N +1.2

### Brass Section  
*sursă hornsec, Separation 48 %, Decay 60 ms*

1. Low Cut 100 Hz 18 dB/oct
2. Bell 320 Hz Q 0.9 · T +0 · N -1.5
3. Bell 1.2 kHz Q 0.8 · T +0 · N +0.8
4. Bell 3.2 kHz Q 0.9 · T +0.8 · N +1
5. High Shelf 10 kHz Q 1 · T +0 · N +0.8

### Woodwinds  
*sursă wood, Separation 42 %, Decay 70 ms*

1. Low Cut 110 Hz 18 dB/oct
2. Bell 350 Hz Q 0.9 · T +0 · N -1.2
3. Bell 1.3 kHz Q 0.8 · T +0 · N +0.8
4. Bell 3.5 kHz Q 0.9 · T +0 · N +1
5. High Shelf 11 kHz Q 1 · T +0 · N +1

### Piano - Intimate  
*sursă piano, Separation 40 %, Decay 75 ms*

1. Low Cut 70 Hz 18 dB/oct
2. Bell 260 Hz Q 1.1 · T +0 · N -1.2
3. Bell 800 Hz Q 1 · T +0 · N +0.6
4. Bell 3 kHz Q 1 · T +0.4 · N +0.8
5. High Shelf 11 kHz Q 1 · T +0 · N +1

### Epic Percussion  
*sursă perc, Separation 62 %, Decay 45 ms*

1. Low Cut 35 Hz 18 dB/oct
2. Bell 70 Hz Q 1 · T +1 · N +1.5
3. Bell 300 Hz Q 1.2 · T +0 · N -2
4. Bell 3.5 kHz Q 1 · T +2 · N +0
5. High Shelf 9 kHz Q 1 · T +1.2 · N +0.5

### Choir  
*sursă vocals, Separation 36 %, Decay 90 ms*

1. Low Cut 120 Hz 18 dB/oct
2. Bell 300 Hz Q 1.2 · T +0 · N -1.5
3. Bell 3 kHz Q 1 · T +0 · N +1.2
4. Bell 7 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 2.5 dB
5. High Shelf 12 kHz Q 1 · T +0 · N +1.5

### Sub Boom & Braam  
*sursă bass, Separation 52 %, Decay 90 ms*

1. Low Cut 22 Hz 36 dB/oct
2. Bell 42 Hz Q 0.9 · T +0 · N +1.2
3. Bell 180 Hz Q 1.2 · T +0 · N -1.5
4. Bell 1.5 kHz Q 1 · T +0.8 · N +0
5. High Cut 6 kHz 18 dB/oct


## Romanian Music

### Voce Pop  
*sursă vocals, Separation 60 %, Decay 50 ms*

1. Low Cut 90 Hz 18 dB/oct
2. Bell 260 Hz Q 1.2 · T +0 · N -1.5
3. Bell 3.2 kHz Q 1 · T +1 · N +1.6
4. Bell 6.8 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 4 dB
5. High Shelf 12 kHz Q 1 · T +0 · N +1.6

### Voce Populară  
*sursă vocals, Separation 54 %, Decay 56 ms*

1. Low Cut 95 Hz 18 dB/oct
2. Bell 280 Hz Q 1.2 · T +0 · N -1.5
3. Bell 2.8 kHz Q 1 · T +0.8 · N +1.8
4. Bell 6.5 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 3.5 dB
5. High Shelf 10 kHz Q 1 · T +0 · N +1.2

### Acordeon  
*sursă piano, Separation 52 %, Decay 55 ms*

1. Low Cut 110 Hz 18 dB/oct
2. Bell 280 Hz Q 1.1 · T +0 · N -1.5
3. Bell 1.2 kHz Q 0.9 · T +0.5 · N +1.2
4. Bell 3.5 kHz Q 1.2 · T +0.5 · N -0.8
5. High Cut 11 kHz 12 dB/oct

### Vioară & Țambal  
*sursă strings, Separation 48 %, Decay 60 ms*

1. Low Cut 160 Hz 18 dB/oct
2. Bell 350 Hz Q 1.1 · T +0 · N -1.5
3. Bell 2.5 kHz Q 0.9 · T +1 · N +1
4. High Shelf 9 kHz Q 1 · T +1 · N +0.8

### Clarinet & Saxofon  
*sursă horn, Separation 54 %, Decay 55 ms*

1. Low Cut 120 Hz 18 dB/oct
2. Bell 330 Hz Q 0.9 · T +0 · N -1.5
3. Bell 1.1 kHz Q 0.8 · T +0 · N +0.8
4. Bell 3 kHz Q 0.9 · T +0.6 · N +1
5. High Shelf 9 kHz Q 1 · T +0 · N +0.8

### Bas  
*sursă bass, Separation 64 %, Decay 46 ms*

1. Low Cut 32 Hz 24 dB/oct
2. Bell 80 Hz Q 1 · T +0 · N +1.3
3. Bell 220 Hz Q 1.4 · T +0 · N -1.5
4. Bell 850 Hz Q 1.2 · T +0.8 · N +1.2
5. High Cut 6 kHz 18 dB/oct

### Tobe & Percuție  
*sursă drums, Separation 68 %, Decay 30 ms*

1. Low Cut 34 Hz 18 dB/oct
2. Bell 75 Hz Q 1.1 · T +1.4 · N -0.5
3. Bell 330 Hz Q 1.2 · T +0 · N -1.5 · dinamic Tonal: Compress, prag -24 dB, raport 2.5:1, plajă 2.5 dB
4. Bell 3.2 kHz Q 0.9 · T +1.6 · N +0
5. High Shelf 10 kHz Q 1 · T +1.2 · N +0

### Sintetizator (Keyboard)  
*sursă lead, Separation 62 %, Decay 46 ms*

1. Low Cut 140 Hz 24 dB/oct
2. Bell 350 Hz Q 1 · T +0 · N -1.5
3. Bell 2.8 kHz Q 1 · T +0.8 · N +1.2
4. High Shelf 10 kHz Q 1 · T +1 · N +1


## 808

### Sub Clean  
*sursă bass, Separation 70 %, Decay 55 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Bell 58 Hz Q 1 · T +0 · N +0.8
3. Bell 210 Hz Q 1.5 · T +0 · N -1.5
4. Bell 2.5 kHz Q 1 · T +1.2 · N +0
5. High Cut 9 kHz 18 dB/oct

### Trap Hard  
*sursă bass, Separation 78 %, Decay 40 ms*

1. Low Cut 25 Hz 24 dB/oct
2. Bell 50 Hz Q 1 · T +0 · N +1.5
3. Bell 180 Hz Q 1.2 · T +0 · N -2
4. Bell 2.8 kHz Q 1 · T +2.5 · N +0
5. Bell 4.5 kHz Q 1.5 · T +1 · N +0

### Translation (Small Speakers)  
*sursă bass, Separation 66 %, Decay 55 ms*

1. Low Cut 28 Hz 24 dB/oct
2. Bell 60 Hz Q 1 · T +0 · N +0.6
3. Bell 140 Hz Q 1 · T +0 · N +1.8
4. Bell 280 Hz Q 1.2 · T +0 · N +1.5
5. Bell 2 kHz Q 1 · T +1 · N +0

### Mono Sub  
*sursă bass, Separation 68 %, Decay 55 ms*

1. Low Cut 24 Hz 24 dB/oct
2. Low Cut 120 Hz 24 dB/oct · Side
3. Bell 55 Hz Q 1 · T +0 · N +1 · Mid
4. Bell 2.5 kHz Q 1 · T +1 · N +0
5. High Cut 10 kHz 18 dB/oct

### Kick Pocket (external sidechain)  
*sursă bass, Separation 70 %, Decay 50 ms*

1. Low Cut 24 Hz 24 dB/oct
2. Bell 55 Hz Q 1.1 · T +0 · N +0 · dinamic Tonal: Compress, prag -30 dB, raport 4:1, plajă 5 dB , sidechain extern
3. Bell 220 Hz Q 1.4 · T +0 · N -1.5
4. Bell 2.5 kHz Q 1 · T +1 · N +0

### Tight Tail  
*sursă bass, Separation 72 %, Decay 45 ms*

1. Low Cut 24 Hz 24 dB/oct
2. Bell 52 Hz Q 0.9 · T +0 · N +0 · dinamic Tonal: Expand, prag -28 dB, raport 3:1, plajă 6 dB
3. Bell 220 Hz Q 1.4 · T +0 · N -1.2
4. Bell 2.5 kHz Q 1 · T +0.8 · N +0

### Long Glide  
*sursă bass, Separation 62 %, Decay 90 ms*

1. Low Cut 22 Hz 24 dB/oct
2. Bell 38 Hz Q 0.9 · T +0 · N +1.2
3. Bell 56 Hz Q 1.2 · T +0 · N +0.8
4. Bell 230 Hz Q 1.3 · T +0 · N -2
5. Bell 800 Hz Q 1 · T +0 · N +0.6

### Distorted & Saturated  
*sursă bass, Separation 70 %, Decay 50 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Bell 70 Hz Q 1 · T +0 · N +0.8
3. Bell 350 Hz Q 1 · T +0 · N -1.5
4. Bell 1.2 kHz Q 1 · T +0 · N +1
5. Bell 6 kHz Q 1.5 · T +0 · N -2.5 · dinamic Tonal: Compress, prag -26 dB, raport 3:1, plajă 3 dB
6. High Cut 14 kHz 12 dB/oct

### Reggaeton Boom  
*sursă bass, Separation 72 %, Decay 50 ms*

1. Low Cut 24 Hz 24 dB/oct
2. Bell 48 Hz Q 1 · T +0 · N +1.8
3. Bell 160 Hz Q 1.2 · T +0 · N -1
4. Bell 2 kHz Q 1 · T +1.5 · N +0

### Lo-fi Warm  
*sursă bass, Separation 60 %, Decay 70 ms*

1. Low Cut 30 Hz 24 dB/oct
2. Bell 65 Hz Q 1 · T +0 · N +0.8
3. Bell 250 Hz Q 1.2 · T +0 · N -1
4. High Shelf 6 kHz Q 1 · T +0 · N -2
5. High Cut 9 kHz 12 dB/oct


## Fix

### Too Bright  
*sursă general, Separation 50 %, Decay 45 ms*

1. Bell 3.5 kHz Q 0.8 · T +0 · N -1.5
2. High Shelf 9 kHz Q 1 · T -1 · N -1.5
3. Bell 5 kHz Q 1.4 · T +0 · N +0 · dinamic Tonal: Compress, prag -28 dB, raport 2.5:1, plajă 3 dB

### Muddy  
*sursă general, Separation 50 %, Decay 45 ms*

1. Bell 250 Hz Q 1 · T +0 · N -2
2. Bell 400 Hz Q 1.2 · T +0 · N -1 · dinamic Tonal: Compress, prag -26 dB, raport 2.5:1, plajă 2.5 dB

### Thin & Weak Low-Mids  
*sursă general, Separation 50 %, Decay 45 ms*

1. Low Shelf 150 Hz Q 1 · T +0 · N +1.5
2. Bell 300 Hz Q 1 · T +0 · N +1

### Harsh Upper Mids  
*sursă general, Separation 50 %, Decay 45 ms*

1. Bell 2.8 kHz Q 1.2 · T +0 · N -2 · dinamic Tonal: Compress, prag -28 dB, raport 3:1, plajă 3 dB
2. Bell 4 kHz Q 1.4 · T -0.8 · N -1

### Boxy  
*sursă general, Separation 50 %, Decay 45 ms*

1. Bell 450 Hz Q 1.5 · T +0 · N -2
2. Bell 650 Hz Q 1.5 · T +0 · N -1

### Honky Mids  
*sursă general, Separation 50 %, Decay 45 ms*

1. Bell 1 kHz Q 1.5 · T +0 · N -2
2. Bell 700 Hz Q 1.2 · T +0 · N -1

### Sub Cleanup  
*sursă general, Separation 50 %, Decay 45 ms*

1. Low Cut 30 Hz 36 dB/oct
2. Bell 100 Hz Q 1 · T +0 · N -0.8

### Mono Bass (Side Low Cut)  
*sursă general, Separation 50 %, Decay 45 ms*

1. Low Cut 140 Hz 24 dB/oct · Side

### De-Ess (Broad)  
*sursă general, Separation 50 %, Decay 45 ms*

1. Bell 7 kHz Q 1.4 · T +0 · N +0 · dinamic T+N: Compress, prag -30 dB, raport 4:1, plajă 4 dB
2. High Shelf 11 kHz Q 1 · T -0.5 · N +0

### Dull - Add Air  
*sursă general, Separation 50 %, Decay 45 ms*

1. High Shelf 10 kHz Q 1 · T +1.5 · N +2
2. Bell 3 kHz Q 1 · T +1 · N +0

### Harsh Cymbals & Hats  
*sursă perc, Separation 70 %, Decay 25 ms*

1. Bell 6 kHz Q 1.5 · T +0 · N -2 · dinamic Tonal: Compress, prag -28 dB, raport 3:1, plajă 3 dB
2. High Shelf 10 kHz Q 1 · T +0 · N -1

### Proximity & Plosives  
*sursă vocals, Separation 60 %, Decay 50 ms*

1. Low Cut 80 Hz 18 dB/oct
2. Bell 200 Hz Q 1.1 · T +0 · N -2


## Spoken Voice

### Podcast - Male Voice  
*sursă vocals, Separation 55 %, Decay 55 ms*

1. Low Cut 80 Hz 24 dB/oct
2. Bell 180 Hz Q 1 · T +0 · N -1.5
3. Bell 3.2 kHz Q 1 · T +0.8 · N +1.5
4. Bell 6.5 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 4 dB
5. High Shelf 11 kHz Q 1 · T +0 · N +1

### Podcast - Female Voice  
*sursă vocals, Separation 55 %, Decay 55 ms*

1. Low Cut 100 Hz 24 dB/oct
2. Bell 250 Hz Q 1 · T +0 · N -1.5
3. Bell 3.5 kHz Q 1 · T +0.8 · N +1.5
4. Bell 7.5 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 4 dB
5. High Shelf 12 kHz Q 1 · T +0 · N +1

### Broadcast Polish  
*sursă vocals, Separation 58 %, Decay 50 ms*

1. Low Cut 90 Hz 24 dB/oct
2. Bell 200 Hz Q 1 · T +0 · N -2
3. Bell 2.5 kHz Q 1 · T +1 · N +1.5
4. Bell 5 kHz Q 1 · T +0.8 · N +0.5
5. Bell 7 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 4 dB
6. High Shelf 11 kHz Q 1 · T +0 · N +1.2

### Interview & Phone Clean-up  
*sursă vocals, Separation 52 %, Decay 55 ms*

1. Low Cut 120 Hz 24 dB/oct
2. Bell 300 Hz Q 1 · T +0 · N -2
3. Bell 1.8 kHz Q 1 · T +0 · N +1
4. Bell 4 kHz Q 1.2 · T +0 · N -1
5. High Cut 9 kHz 18 dB/oct

### Voice-over - Warm Documentary  
*sursă vocals, Separation 50 %, Decay 65 ms*

1. Low Cut 75 Hz 24 dB/oct
2. Bell 120 Hz Q 1 · T +0 · N +1
3. Bell 280 Hz Q 1.1 · T +0 · N -1.5
4. Bell 3 kHz Q 1 · T +0.4 · N +1
5. Bell 6.5 kHz Q 2.5 · T +0 · N +0 · dinamic T+N: Compress, prag -28 dB, raport 4:1, plajă 3.5 dB

### Dialogue & Video Clarity  
*sursă vocals, Separation 60 %, Decay 48 ms*

1. Low Cut 100 Hz 24 dB/oct
2. Bell 250 Hz Q 1 · T +0 · N -1.5
3. Bell 3 kHz Q 1 · T +1.2 · N +1.5
4. Bell 5.5 kHz Q 1.2 · T +0.8 · N +0
5. High Shelf 10 kHz Q 1 · T +0 · N +0.8

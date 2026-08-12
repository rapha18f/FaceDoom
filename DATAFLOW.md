# 🎯 FaceDoom - Fluxo de Dados Completo

## Pipeline Visual

```
┌─────────────────────────────────────────────────────────────────────────┐
│                         FaceDoom System Flow                            │
└─────────────────────────────────────────────────────────────────────────┘

┏━━━━━━━━━━━━━━━┓
┃   WEBCAM      ┃
┃   (Camera)    ┃
┗━━━━━┬━━━━━━━━┛
      │
      │ cv::Mat frame (BGR, 960x720)
      │
      ▼
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃    FaceTracker::Process()        ┃
┃  Detecta características faciais ┃
┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫
┃ 1. Haar Cascade - Rosto          ┃
┃ 2. Haar Cascade - Olhos          ┃
┃ 3. Haar Cascade - Sorriso ✨     ┃
┃    → Score de confiança          ┃
┃    → Requer 6 frames             ┃
┃ 4. Análise de contornos - Bico   ┃
┃ 5. Detecção HSV - Pele/Mãos      ┃
┃ 6. Cálculo posição cabeça        ┃
┃ 7. Detecção zonas laterais       ┃
┗━━━━━┬━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
      │
      │ FaceData { 
      │   headLeft, headRight, headUp, headDown,
      │   smile ✨ (com score!), pout,
      │   leftHandOpen, rightHandOpen, bothHandsOpen,
      │   faceLeftZone, faceRightZone, faceFound
      │ }
      │
      ▼
┏━━━━━━━━━━━━━━━━━━━━━━┓
┃  Gesture::Process()  ┃
┃  Mapeia → Teclas     ┃
┣━━━━━━━━━━━━━━━━━━━━━┫
┃ headUp         → forward       ┃
┃ headDown       → backward      ┃
┃ headLeft       → turnLeft      ┃
┃ headRight      → turnRight     ┃
┃ smile ✨       → fire ✨       ┃
┃ pout           → weaponNext    ┃
┃ rightHandOpen  → use           ┃
┃ leftHandOpen   → automap       ┃
┃ bothHandsOpen  → pause         ┃
┃ faceLeftZone   → strafeLeft    ┃
┃ faceRightZone  → strafeRight   ┃
┗━━━━━┬━━━━━━━━━━━━━━━━┛
      │
      │ FaceState {
      │   forward, backward, turnLeft, turnRight,
      │   fire ✨, run, use, automap, pause,
      │   weaponNext, strafeLeft, strafeRight
      │ }
      │
      ├──────────────────┬─────────────────┐
      │                  │                 │
      ▼                  ▼                 ▼
┏━━━━━━━━━━━━━━┓   ┏━━━━━━━━━━━━━━┓   ┏━━━━━━━━━━━━━━━━┓
┃  DoomInput   ┃   │ SessionLogger┃   │  Visualização  │
┃  ::Update()  ┃   │              ┃   │   (OpenCV)     │
┣━━━━━━━━━━━━━━┫   ├──────────────┤   └━━━━━━━━━━━━━━━━┘
┃ Windows API  ┃   │ Registra em  │
┃ (SendInput)  ┃   │ arquivo .txt │   Mostra debug na
┃              ┃   │              ┃   janela da câmera
┃ Envia:       ┃   │ LogFrame():  │
┃ ↑ UP         ┃   │  - Frame #   │   • Bounding boxes
┃ ↓ DOWN       ┃   │  - Ações     │   • Centro do rosto
┃ ← LEFT       ┃   │  - Timestamp │   • Status gestos
┃ → RIGHT      ┃   │              │   • Regiões detectadas
┃ Space        ┃   │ EndSession():│
┃ Tab          ┃   │  - Duração   │
┃ Esc          ┃   │  - Stats     │
┃              ┃   │  - %Uso      │
┗━━━━━┬━━━━━━━━┛   └────┬─────────┘
      │                 │
      │                 │
      ▼                 ▼
┏━━━━━━━━━━━━━┓   ┏━━━━━━━━━━━━━━━━━━━━┓
┃   DOOM      ┃   ┃ face_doom_session   ┃
┃  GAME       ┃   ┃ .txt                ┃
┃             ┃   ├────────────────────┤
┃ Recebe      ┃   │ Session Started...  │
┃ teclas      ┃   │ Frame 1 | HeadUp    │
┃ e executa   ┃   │ Frame 2 | HeadUp    │
┃ ações       ┃   │ Frame 3 | Smile ✨  │
┃             ┃   │ ...                 │
┗━━━━━━━━━━━━━┛   │ STATISTICS          │
                  │ Duration: 450s      │
                  │ Total Frames: 13500 │
                  │ Fire: 4.2%          │
                  │ Forward: 35%        │
                  │ ...                 │
                  └────────────────────┘
```

---

## Detalhes de Cada Etapa

### 1️⃣ CAPTURA (Camera.cpp)

```
┌──────────────────┐
│   Webcam (960x720, BGR)
└────────┬─────────┘
         │ cv::VideoCapture
         │ cap >> frame
         ▼
    ┌────────────┐
    │ cv::flip() │ (Mirror)
    └────┬───────┘
         │ Inverte eixo X
         ▼
    ┌──────────────────┐
    │ Frame processado │
    └────────┬─────────┘
             │
             → Próxima etapa
```

### 2️⃣ PROCESSAMENTO (FaceTracker.cpp)

```
Input: cv::Mat frame (BGR)

Step 1: Converter para Grayscale
  frame → cv::cvtColor() → gray

Step 2: Equalizar Histograma
  gray → cv::equalizeHist() → gray (melhor contraste)

Step 3: Detectar Rosto
  gray → faceCascade.detectMultiScale() → faces[]
  Se vazio → retorna FaceData vazio
  Se múltiplo → pega o maior

Step 4: Extrair Centro do Rosto
  faceRect → faceCenter (x, y)
  frameCenter = (cols/2, rows/2)

Step 5: Normalizar Posição
  deltaX = (faceCenter.x - frameCenter.x) / cols
  deltaY = (faceCenter.y - frameCenter.y) / rows

Step 6: Smooth (Filtro Exponencial)
  smoothX = 0.45 * deltaX + 0.55 * smoothX_anterior

Step 7: Aplicar Deadzone
  if abs(smoothX) < 0.10 → não é head turn

Step 8: Detectar Cabeça (Head Turns)
  if smoothX < -0.10 → headLeft = true
  if smoothX > +0.10 → headRight = true
  
Step 9: Detectar Cabeça (Head Tilts)
  if smoothY < -0.10 → headUp = true
  if smoothY > +0.10 → headDown = true

Step 10: Detectar Sorriso ✨ MELHORADO
  ├─ Extrair ROI da boca
  ├─ smileCascade.detectMultiScale(..., 35, ..., (35,20))
  ├─ Calcular Score de Confiança:
  │   ├─ Se 0 detecções: score = 0.0
  │   ├─ Se 1 detecção: score = 0.3
  │   └─ Se 2+ detecções: score = 0.25*N + tamanhoBonus
  ├─ if score >= 0.5:
  │   ├─ smilePositiveFrames++
  │   └─ smileNegativeFrames = 0
  ├─ else:
  │   ├─ smileNegativeFrames++
  │   └─ smilePositiveFrames--
  ├─ if smilePositiveFrames >= 6:
  │   └─ smileConfirmed = true
  └─ if smileNegativeFrames >= 3:
     └─ smileConfirmed = false

Step 11: Detectar Biquinho
  ├─ Extrair ROI da boca
  ├─ Blur + AdaptiveThreshold
  ├─ findContours()
  └─ Analisar forma (proporção H/W)

Step 12: Detectar Mãos
  ├─ Converter para HSV
  ├─ inRange() com ranges de pele
  ├─ Contar pixels em regiões laterais
  └─ if pixelsCount > 1800: mãoAberta = true

Step 13: Detectar Zonas Laterais
  ├─ normalizedX = faceCenter.x / cols
  ├─ if normalizedX < 0.20: faceLeftZone = true
  └─ if normalizedX > 0.80: faceRightZone = true

Output: FaceData
```

### 3️⃣ MAPEAMENTO (Gesture.cpp)

```
Input: FaceData

if bothHandsOpen:
  → pause = true
  → retorna

state.forward = data.headUp
state.backward = data.headDown
state.turnLeft = data.headLeft
state.turnRight = data.headRight

if (forward || backward || turnLeft || turnRight):
  → run = true

state.strafeLeft = data.faceLeftZone
state.strafeRight = data.faceRightZone

state.fire = data.smile ✨

state.use = data.rightHandOpen AND NOT data.leftHandOpen
state.automap = data.leftHandOpen AND NOT data.rightHandOpen

state.weaponNext = data.pout

Output: FaceState
```

### 4️⃣ ENTRADA (DoomInput.cpp)

```
Input: FaceState

DoomInput::Update(FaceState state):
  ├─ SetKeyState(VK_UP, state.forward)
  ├─ SetKeyState(VK_DOWN, state.backward)
  ├─ SetKeyState(VK_LEFT, state.turnLeft)
  ├─ SetKeyState(VK_RIGHT, state.turnRight)
  ├─ SetKeyState(VK_SPACE, state.use)
  ├─ SetKeyState('A', state.strafeLeft)
  ├─ SetKeyState('D', state.strafeRight)
  ├─ SetKeyState('L', state.fire) ✨
  ├─ SetKeyState(VK_TAB, state.automap)
  ├─ SetKeyState(VK_SHIFT, state.run)
  ├─ SendKeyPress(VK_NEXT, state.weaponNext)
  └─ SendKeyPress(VK_ESCAPE, state.pause)

SetKeyState(): Usa Windows API
  ├─ INPUT structure
  ├─ INPUT_KEYBOARD type
  ├─ MapVirtualKeyA (VK → Scancode)
  ├─ SendInput() (envia ao Doom)
  └─ Reusa estado se já pressionada
```

### 5️⃣ LOGGING (SessionLogger.cpp)

```
StartSession():
  ├─ sessionStart = now()
  ├─ Open file: "face_doom_session.txt"
  └─ LogHeader()

Loop principal:
  LogFrame(frameNumber, FaceData, FaceState):
    ├─ if faceFound:
    │  ├─ Write: "Frame N | "
    │  ├─ Append: "HeadUp " (se true)
    │  ├─ Append: "Smile " (se true)
    │  ├─ Write: "\n"
    │  └─ Contabilizar ações
    │     ├─ totalFire++ (se fire)
    │     ├─ totalForward++ (se forward)
    │     └─ ... (todas as ações)
    └─

EndSession():
  ├─ Calcular duração (now - sessionStart)
  ├─ LogFooter():
  │  ├─ Escrever: Session Ended
  │  ├─ Escrever: Total Duration
  │  ├─ Escrever: Total Frames
  │  └─ Escrever: STATISTICS
  │     ├─ Fire: 45 frames (3.50%)
  │     ├─ Forward: 500 frames (38.75%)
  │     └─ ... (todas as ações com %)
  └─ Close file
```

---

## Fluxo de Sorriso Detalhado

```
Frame 1:  1 detecção Haar      → score = 0.30 → NÃO confirma
Frame 2:  1 detecção Haar      → score = 0.30 → NÃO confirma
Frame 3:  2 detecções Haar     → score = 0.55 → smilePositiveFrames = 1
Frame 4:  2 detecções Haar     → score = 0.55 → smilePositiveFrames = 2
Frame 5:  3 detecções Haar     → score = 0.75 → smilePositiveFrames = 3
Frame 6:  3 detecções Haar     → score = 0.75 → smilePositiveFrames = 4
Frame 7:  3 detecções Haar     → score = 0.75 → smilePositiveFrames = 5
Frame 8:  3 detecções Haar     → score = 0.75 → smilePositiveFrames = 6
          ✅ smilePositiveFrames >= 6 → smileConfirmed = TRUE
          ✅ Gesture mapeia data.smile = true → state.fire = true
          ✅ DoomInput envia tecla de tiro

Frame 9:  1 detecção Haar      → score = 0.30 → smileNegativeFrames = 1
Frame 10: 0 detecções Haar     → score = 0.00 → smileNegativeFrames = 2
Frame 11: 0 detecções Haar     → score = 0.00 → smileNegativeFrames = 3
          ✅ smileNegativeFrames >= 3 → smileConfirmed = FALSE
          ✅ data.smile = false
```

---

## Estruturas de Dados

### FaceData.h
```cpp
struct FaceData {
    bool faceFound = false;          // Rosto detectado?
    
    // Movimentos de cabeça
    bool headLeft = false;            // Virou para esquerda
    bool headRight = false;           // Virou para direita
    bool headUp = false;              // Inclinou para cima
    bool headDown = false;            // Inclinou para baixo
    
    // Zonas laterais
    bool faceLeftZone = false;        // Rosto em zona esquerda
    bool faceRightZone = false;       // Rosto em zona direita
    
    // Expressões
    bool smile = false;               // Sorriso ✨ (COM SCORE DE CONFIANÇA!)
    bool pout = false;                // Biquinho
    
    // Mãos
    bool rightHandOpen = false;       // Mão direita aberta
    bool leftHandOpen = false;        // Mão esquerda aberta
    bool bothHandsOpen = false;       // Ambas abertas
};
```

### FaceState.h
```cpp
struct FaceState {
    bool forward = false;        // Mover para frente
    bool backward = false;       // Mover para trás
    bool turnLeft = false;       // Virar para esquerda
    bool turnRight = false;      // Virar para direita
    bool strafeLeft = false;     // Strafe esquerda
    bool strafeRight = false;    // Strafe direita
    bool fire = false;           // Disparo ✨ (do sorriso!)
    bool run = false;            // Correr
    bool use = false;            // Usar (Space)
    bool automap = false;        // Mapa (Tab)
    bool pause = false;          // Pausar (Esc)
    bool weaponNext = false;     // Próxima arma
};
```

---

## Arquivo de Log (face_doom_session.txt)

```
========================================
       FACEDOOM SESSION LOG
========================================

Session Started: Tue Aug 12 15:30:00 2026

========================================
FRAME LOG:
========================================

Frame 1 | HeadUp
Frame 2 | HeadUp
Frame 3 | HeadUp LeftZone
Frame 4 | HeadRight
Frame 5 | HeadRight Smile Smile Smile Smile Smile Smile ✨
Frame 6 | HeadUp LeftHand
Frame 7 | HeadUp LeftHand
Frame 8 | HeadDown RightHand
Frame 9 | HeadLeft
Frame 10 | 

... muitos frames ...

========================================
SESSION STATISTICS
========================================

Total Duration: 450 seconds
Total Frames: 13500

Fire (Smile): 127 frames (0.94%) ✨
Forward: 4000 frames (29.63%)
Backward: 1200 frames (8.89%)
... etc
```

---

**Última Atualização**: 2026-08-12  
**Versão**: 2.0 Final  
**Status**: ✅ Completo e Documentado

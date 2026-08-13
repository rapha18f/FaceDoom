# Guia de Diagrama de Classes - FaceDoom

## 📊 Visão Geral da Arquitetura

O arquivo `FaceDoom_ClassDiagram.puml` contém um diagrama UML completo da arquitetura do FaceDoom incluindo a nova classe `SessionRecorder`.

## 🎨 Como Visualizar o Diagrama

### Opção 1: Online (Recomendado - Mais Rápido)

1. Acesse: https://www.plantuml.com/plantuml/uml/
2. Abra o arquivo `FaceDoom_ClassDiagram.puml`
3. Copie todo o conteúdo
4. Cole no editor online
5. Clique em "Submit" para visualizar

### Opção 2: Visual Studio Code

#### Instalação da Extensão
1. Abra VS Code
2. Vá em Extensions (Ctrl+Shift+X)
3. Procure por "PlantUML"
4. Instale a extensão oficial de PlantUML

#### Visualizar Diagrama
1. Abra `FaceDoom_ClassDiagram.puml`
2. Pressione `Alt+D` para preview
3. Ou clique no botão "Preview PlantUML" no canto superior

### Opção 3: IntelliJ IDEA / WebStorm

1. Instale plugin: PlantUML Integration
2. Abra arquivo `.puml`
3. Clique com botão direito → "Show PlantUML Diagram"

### Opção 4: Linha de Comando (Windows)

#### Pré-requisitos
```bash
# Instalar PlantUML (via Chocolatey)
choco install plantuml
```

#### Gerar Imagem
```bash
# PNG
plantuml FaceDoom_ClassDiagram.puml -o output_images/

# PDF
plantuml FaceDoom_ClassDiagram.puml -tpdf -o output_images/

# SVG (recomendado para documentação web)
plantuml FaceDoom_ClassDiagram.puml -tsvg -o output_images/
```

### Opção 5: Docker

```bash
docker run --rm -v $(pwd):/work plantuml/plantuml \
    FaceDoom_ClassDiagram.puml -o output_images/
```

---

## 📐 Componentes do Diagrama

### **Structs (Estruturas de Dados)**

#### FaceData
Contém dados brutos detectados pelo OpenCV:
```
┌─ Detectors
├─ Head Movement (cabeça)
├─ Face Position (posição do rosto)
├─ Expressions (expressões)
└─ Hands (mãos)
```

#### FaceState
Contém ações mapeadas para o Doom:
```
┌─ Movement (frente/trás)
├─ Rotation (girar)
├─ Strafe (movimento lateral)
├─ Modifiers (modificadores)
├─ Actions (ações)
└─ Weapon (seleção de arma)
```

### **Classes**

#### Camera
```cpp
- cap: cv::VideoCapture
- isOpen: bool

+ open()
+ close()
+ capture()
+ setResolution()
```
**Responsabilidade**: Capturar frames da webcam

#### FaceTracker
```cpp
- faceCascade, eyeCascade, smileCascade
- smoothX, smoothY
- headLeftState, headRightState, etc.
- lastFaceCenter

+ initialize()
+ Process(frame) → FaceData
```
**Responsabilidade**: Detectar rosto e movimentos usando Haar Cascades

#### Gesture
```cpp
- previousPout
- previousLeftHand, previousRightHand, previousBothHands

+ Process(data) → FaceState
```
**Responsabilidade**: Mapear dados brutos para ações do jogo

#### DoomInput
```cpp
- hwnd: void*

+ Update(state)
+ SendKeyPress(), SendKey()
+ (múltiplos métodos privados)
```
**Responsabilidade**: Simular pressionamento de teclas no Windows

#### SessionRecorder ⭐ (NOVO)
```cpp
- outputFile: std::ofstream
- sessionStartTime
- frameCount: int

+ StartSession()
+ EndSession()
+ RecordFrameData(data)
+ RecordFaceState(state)
+ IsRecording()
```
**Responsabilidade**: Gravar todos os eventos em arquivo .txt com timestamps

---

## 🔄 Fluxo de Dados do Sistema

```
┌─────────┐
│ Camera  │  Captura frames da webcam
└────┬────┘
     │ cv::Mat frame
     ↓
┌──────────────┐
│ FaceTracker  │  Detecta rosto, cabeça, mãos, expressões
└────┬─────────┘
     │ FaceData data
     ├─────────────────────────┐
     │                         │
     ↓                         ↓
┌──────────────────┐   ┌─────────────────────┐
│ SessionRecorder  │   │ Gesture             │  Interpreta dados
│.RecordFrameData()│   └────┬────────────────┘
└──────────────────┘        │ FaceState state
                            ├─────────────────────────┐
                            │                         │
                            ↓                         ↓
                    ┌──────────────────┐   ┌─────────────────────┐
                    │ SessionRecorder  │   │ DoomInput           │  Simula teclas
                    │.RecordFaceState()│   └────┬────────────────┘
                    └──────────────────┘        │
                                                ↓
                                        ┌─────────────────┐
                                        │ Doom Engine     │
                                        └─────────────────┘
```

---

## 📝 Notação UML Utilizada

| Símbolo | Significado |
|---------|------------|
| `-` (private) | Atributos privados |
| `+` (public) | Métodos públicos |
| `→` (produces) | Relação de produção de dados |
| `←` (consumes) | Relação de consumo de dados |

---

## 🎯 Relações entre Classes

### Consumo/Produção de Dados
```
Camera --> cv::Mat
         └─> (produz) Frame capturado da câmera

FaceTracker --> cv::Mat
             └─> (consome) Frame
             └─> (produz) FaceData

Gesture --> FaceData
         └─> (consome) Dados faciais brutos
         └─> (produz) FaceState

DoomInput --> FaceState
           └─> (consome) Estado do jogo
           └─> (produz) Eventos de teclado

SessionRecorder --> FaceData, FaceState
                 └─> (consome) Ambos
                 └─> (produz) Arquivo .txt
```

---

## 📁 Arquivos Relacionados

| Arquivo | Tipo | Propósito |
|---------|------|----------|
| `FaceDoom_ClassDiagram.puml` | Diagrama UML | Visualizar arquitetura |
| `SessionRecorder.h` | Header C++ | Interface do gravador |
| `SessionRecorder.cpp` | Implementação | Lógica de gravação |
| `main.cpp` | Aplicação | Loop principal integrado |

---

## 🚀 Gerar Múltiplos Formatos

### Script para Windows (gerar_diagramas.bat)
```batch
@echo off
echo Gerando diagramas...

plantuml FaceDoom_ClassDiagram.puml -tpng -o output_images/
echo PNG gerado: output_images/FaceDoom_ClassDiagram.png

plantuml FaceDoom_ClassDiagram.puml -tpdf -o output_images/
echo PDF gerado: output_images/FaceDoom_ClassDiagram.pdf

plantuml FaceDoom_ClassDiagram.puml -tsvg -o output_images/
echo SVG gerado: output_images/FaceDoom_ClassDiagram.svg

echo Processo completo!
```

### Script para Linux (gerar_diagramas.sh)
```bash
#!/bin/bash
echo "Gerando diagramas..."

mkdir -p output_images

plantuml FaceDoom_ClassDiagram.puml -tpng -o output_images/
echo "PNG gerado: output_images/FaceDoom_ClassDiagram.png"

plantuml FaceDoom_ClassDiagram.puml -tpdf -o output_images/
echo "PDF gerado: output_images/FaceDoom_ClassDiagram.pdf"

plantuml FaceDoom_ClassDiagram.puml -tsvg -o output_images/
echo "SVG gerado: output_images/FaceDoom_ClassDiagram.svg"

echo "Processo completo!"
```

---

## 📊 Interpretando o Diagrama

### Leitura da Esquerda para Direita
```
struct FaceData                              class FaceTracker
    │                                            │
    ├─ Contém detecções de rosto         ├─ Detecta usando Haar Cascades
    ├─ Movimentos de cabeça              ├─ Usa OpenCV
    ├─ Expressões faciais                └─ Produz FaceData
    └─ Detecção de mãos
```

### Relacionamento de Dados
```
Camera 
  ↓ output: cv::Mat
FaceTracker 
  ↓ output: FaceData
  ├─→ SessionRecorder [grava dados brutos]
  ↓
Gesture 
  ↓ output: FaceState
  ├─→ SessionRecorder [grava ações]
  ↓
DoomInput
```

---

## 🎨 Personalização do Diagrama

Para modificar cores, fontes ou layout:

1. Editar `FaceDoom_ClassDiagram.puml`
2. Adicionar directives no início:
```plantuml
!define MYCOLOR1 #FF6B6B
!define MYCOLOR2 #4ECDC4

class Camera {
    ' ... código
}
```

3. Regenerar o diagrama

---

## ✅ Checklist de Diagrama

- ✅ Todas as 6 classes/structs principais incluídas
- ✅ Atributos privados (-) e públicos (+) diferenciados
- ✅ Métodos com assinaturas corretas
- ✅ Relações de dados documentadas
- ✅ SessionRecorder integrado
- ✅ Notas explicativas adicionadas
- ✅ Formato válido PUML
- ✅ Pronto para gerar em PNG, PDF, SVG

---

## 📚 Referências

- PlantUML Docs: https://plantuml.com/class-diagram
- UML Class Diagram: https://www.uml-diagrams.org/class-diagrams-overview.html
- PlantUML Online: https://www.plantuml.com/plantuml/uml/

---

## 💡 Dicas

1. **Compartilhar Diagrama**
   - Use formato SVG para web (escalável)
   - Use PNG para relatórios (compacto)
   - Use PDF para impressão

2. **Atualizar Diagrama**
   - Sempre que adicionar/modificar classes
   - Manter sincronizado com código

3. **Integrar em Documentação**
   - Adicionar diagrama em README.md
   - Referenciar em wiki do projeto
   - Incluir em apresentações

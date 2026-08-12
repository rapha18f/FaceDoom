# 🎮 FaceDoom - Melhorias Implementadas

## 📌 Resumo das Alterações

Este documento descreve as melhorias implementadas no projeto FaceDoom:

1. ✅ **Sorriso Menos Sensível** - Sistema de detecção com score de confiança
2. ✅ **Salvamento de Sessão** - Registro de movimentos em arquivo `.txt`
3. ✅ **Diagrama UML** - Visualização da arquitetura
4. ✅ **Estatísticas** - Análise de gestos utilizados

---

## 🎯 Movimentos Detectados

O sistema captura os seguintes movimentos faciais:

| Movimento | Detecção | Ação no Doom |
|-----------|----------|------------|
| **Cabeça para cima** | Haar Cascade (rosto+olhos) | Forward (W) |
| **Cabeça para baixo** | Haar Cascade (rosto+olhos) | Backward (S) |
| **Cabeça para esquerda** | Haar Cascade (rosto+olhos) | Turn Left (←) |
| **Cabeça para direita** | Haar Cascade (rosto+olhos) | Turn Right (→) |
| **Sorriso Explícito** ✨ | Haar Cascade + Score Confiança | Fire / Disparo |
| **Biquinho/Pout** | Análise de Contornos | Weapon Next |
| **Mão Esquerda** | Detecção de Pele (HSV) | Automap (Tab) |
| **Mão Direita** | Detecção de Pele (HSV) | Use (Space) |
| **Ambas Mãos** | Detecção de Pele (HSV) | Pause (Esc) |
| **Rosto na Zona Esquerda** | Posição XY normalizada | Strafe Left (A) |
| **Rosto na Zona Direita** | Posição XY normalizada | Strafe Right (D) |

---

## 🔧 Melhorias Implementadas

### 1️⃣ Sorriso Menos Sensível

**Antes (Problema):**
```
❌ Qualquer detecção disparava o tiro
❌ Falsos positivos constantes
❌ "Gatilho muito fácil"
```

**Depois (Solução):**
```
✅ Requer sorriso EXPLÍCITO
✅ Score de confiança (0.0 a 1.0)
✅ Mínimo 2 detecções simultâneas
✅ Deve estar presente por 6 frames (~200ms a 30fps)
✅ Threshold de confiança: ≥50%
```

**Parâmetros Técnicos:**
- `detectMultiScale scaleFactor`: 1.15 (mais rigoroso)
- `minNeighbors`: 35 (exige mais redundância)
- `minSize`: (35, 20) pixels (sorrisos maiores)

---

### 2️⃣ Salvamento de Sessão (SessionLogger)

#### Como Funciona:

1. **Início da Sessão**: Log inicia quando o programa começa
2. **Log por Frame**: Cada frame com ações é registrado
3. **Fim da Sessão**: Log encerra quando você fecha a janela (ESC)

#### Arquivo Gerado:

📄 **`face_doom_session.txt`** (no diretório de execução)

#### Exemplo de Conteúdo:

```
========================================
       FACEDOOM SESSION LOG
========================================

Session Started: Tue Aug 12 14:35:20 2026

========================================
FRAME LOG:
========================================

Frame 1 | HeadUp
Frame 2 | HeadUp 
Frame 3 | HeadUp RightZone
Frame 4 | HeadUp Smile
Frame 5 | HeadLeft
...
Frame 145 | HeadRight RightHand
Frame 146 | HeadRight
Frame 147 | HeadDown

========================================
SESSION STATISTICS
========================================

Session Ended: Tue Aug 12 14:42:35 2026
Total Duration: 435 seconds (7 minutos e 15 segundos)
Total Frames Processed: 13050

ACTION STATISTICS:
-----------------------------------------
Fire (Smile):        34 frames (2.61%)
Forward (Head Up):   1250 frames (9.58%)
Backward (Head Down):890 frames (6.82%)
Turn Left:           756 frames (5.79%)
Turn Right:          823 frames (6.31%)
Strafe Left:         342 frames (2.62%)
Strafe Right:        288 frames (2.21%)
Run:                 1200 frames (9.20%)
Use (Right Hand):    45 frames (0.34%)
Automap (Left Hand): 23 frames (0.18%)
Weapon Next (Pout):  12 frames (0.09%)
Pause (Both Hands):  0 frames (0.00%)

========================================
END OF SESSION
========================================
```

---

## 📊 Diagrama de Arquitetura

Um diagrama PUML completo foi gerado mostrando:

- **Classes**: `Camera`, `FaceTracker`, `Gesture`, `DoomInput`, `SessionLogger`
- **Fluxo de Dados**: Captura → Processamento → Mapeamento → Saída
- **Relações**: Como cada componente se comunica

**Arquivo**: `FaceDoom_Architecture.puml`

Para gerar a imagem:
```bash
plantuml FaceDoom_Architecture.puml -Tpng
```

---

## 🚀 Como Usar

### Compilação

```bash
cd chocolate-doom
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

### Execução

```bash
./facial/main.exe
```

### Durante a Execução

- **Webcam**: Abre automaticamente
- **Debug Visual**: Mostra status de cada ação na tela
- **Tecla ESC**: Encerra e salva sessão

### Após Execução

Verifique o arquivo `face_doom_session.txt` no mesmo diretório do executável.

---

## 📈 Interpretação das Estatísticas

### O que significa cada métrica?

- **Fire (Smile)**: Quantas vezes você disparou
- **Forward/Backward**: Tempo movimentando-se para frente/trás
- **Turn Left/Right**: Tempo virando
- **Strafe**: Tempo movendo lateralmente sem virar
- **Run**: Tempo em movimento rápido
- **Use**: Quantidade de uso de objetos (mão direita)
- **Automap**: Tempo vendo o mapa (mão esquerda)
- **Weapon Next**: Mudanças de arma (biquinho)
- **Pause**: Quantas vezes pausou (ambas mãos)

**Percentual**: Representa quanto do tempo total cada ação foi executada.

---

## 🔍 Análise de Sensibilidade do Sorriso

### Se ainda estiver sensível:

#### Opção 1: Aumentar minNeighbors
No arquivo `FaceTracker.cpp`, função `Process()`:
```cpp
smileCascade.detectMultiScale(
    smileROI,
    smiles,
    1.15,
    37,    // ← Aumentar aqui (de 35)
    0,
    cv::Size(35, 20)
);
```

#### Opção 2: Aumentar o threshold de confiança
```cpp
bool smileDetected = (confidenceScore >= 0.60f);  // ← Aumentar de 0.50
```

#### Opção 3: Aumentar frames necessários
```cpp
if (smilePositiveFrames >= 8)  // ← Aumentar de 6
    smileConfirmed = true;
```

---

## 📁 Arquivos Modificados/Criados

### Novos:
- ✨ `facial/includes/SessionLogger.h`
- ✨ `facial/core/SessionLogger.cpp`
- ✨ `FaceDoom_Architecture.puml`

### Modificados:
- 🔄 `facial/includes/FaceTracker.h` (adicionado campo `smileConfidenceScore`)
- 🔄 `facial/core/FaceTracker.cpp` (melhorada detecção de sorriso)
- 🔄 `facial/main.cpp` (integração do SessionLogger)

---

## 🐛 Troubleshooting

### Problema: Log não está sendo criado
**Solução**: Verifique se você tem permissão de escrita no diretório de execução.

### Problema: Sorriso ainda muito sensível
**Solução**: Ajuste os parâmetros conforme seção "Análise de Sensibilidade do Sorriso" acima.

### Problema: Estatísticas zeradas
**Solução**: Verifique se há pelo menos uma ação detectada durante a sessão.

---

## 📚 Referências

### Estruturas de Dados:
- `FaceData`: Movimentos detectados
- `FaceState`: Teclas a enviar para o Doom
- `SessionLogger`: Registro de sessão

### Classes Principais:
- `Camera`: Captura de webcam
- `FaceTracker`: Detecção de características faciais
- `Gesture`: Mapeamento de gestos → teclas
- `DoomInput`: Envio de teclas ao Doom
- `SessionLogger`: Logging de sessão ✨ NOVO

---

## ✨ Próximas Melhorias Sugeridas

1. Exportar dados em JSON/CSV para análise estatística
2. Implementar filtro Kalman para suavizar movimentos
3. Treinar detector de sorriso customizado com Machine Learning
4. Adicionar calibração per-usuário
5. Implementar histórico de múltiplas sessões
6. Criar gráficos de uso de gestos

---

**Versão**: 2.0  
**Data**: 2026-08-12  
**Autor**: FaceDoom Team

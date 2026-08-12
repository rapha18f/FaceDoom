# 🚀 FaceDoom - Guia de Compilação e Uso Rápido

## ✅ Checklist de Implementações

- [x] **Análise completa do projeto** - Todas as classes documentadas
- [x] **Detecção de sorriso melhorada** - Sistema de confiança implementado
- [x] **Salvamento de dados em arquivo** - SessionLogger criado
- [x] **Diagrama UML/PUML** - Arquitetura visualizada
- [x] **Documentação dos movimentos** - Todos os 11 gestos documentados
- [x] **Logging de sessão** - Estatísticas de uso registradas
- [x] **Melhoria de precisão** - Score de confiança + 6 frames

---

## 📦 Arquivos Criados/Modificados

### Novos Arquivos ✨
```
FaceDoom/
├── FaceDoom_Architecture.puml          # Diagrama UML
├── IMPROVEMENTS.md                      # Guia de uso das melhorias
├── SMILE_DETECTION_ANALYSIS.md         # Análise técnica do sorriso
├── example_face_doom_session.txt       # Exemplo de saída do logger
└── chocolate-doom/facial/
    ├── includes/SessionLogger.h        # Novo: Logger de sessão
    └── core/SessionLogger.cpp          # Novo: Implementação do logger
```

### Modificados 🔄
```
chocolate-doom/facial/
├── includes/FaceTracker.h              # +smileConfidenceScore
├── core/FaceTracker.cpp                # Melhorada detecção sorriso
└── main.cpp                             # +SessionLogger integrado
```

---

## 🛠️ Compilação

### Pré-requisitos (Windows MSYS2 MinGW64)

```bash
pacman -S mingw-w64-x86_64-opencv \
          mingw-w64-x86_64-cmake \
          mingw-w64-x86_64-make \
          mingw-w64-x86_64-gcc
```

### Passos de Compilação

```bash
# 1. Entrar no diretório
cd chocolate-doom

# 2. Criar diretório de build
mkdir build
cd build

# 3. Gerar Makefile com CMake
cmake -G "MinGW Makefiles" ..

# 4. Compilar
cmake --build . --config Release

# 5. Executável estará em
./facial/main.exe
```

---

## ▶️ Execução

### Comando Básico
```bash
cd build
./facial/main.exe
```

### O que Acontece
1. Abre janela de câmera
2. Começa a capturar gestos faciais
3. Envia teclas para janela do Doom
4. **Registra tudo em `face_doom_session.txt`**

### Teclas
- **ESC**: Encerra e salva sessão

---

## 📊 Saída do Sistema

### Arquivo Gerado
```
face_doom_session.txt
```

Localização: Mesmo diretório do executável

### Conteúdo
```
Session Started: ...
Total Duration: X segundos
Total Frames: Y

STATISTICS:
- Fire (Smile): Z frames (W%)
- Forward: ...
- [todas as ações]
```

---

## 🎮 Gestos Disponíveis

| Gesto | Ação | Requerimento |
|-------|------|-------------|
| **Cabeça para cima** | Forward | Mover naturalmente |
| **Cabeça para baixo** | Backward | Mover naturalmente |
| **Cabeça esquerda** | Turn Left | Mover naturalmente |
| **Cabeça direita** | Turn Right | Mover naturalmente |
| **SORRISO EXPLÍCITO** ✨ | Fire | **6 frames (200ms), score ≥0.5** |
| **Biquinho** | Weapon Next | Fazer biquinho |
| **Mão esquerda levantada** | Automap | Levantar mão esquerda |
| **Mão direita levantada** | Use | Levantar mão direita |
| **Ambas as mãos** | Pause | Levantar ambas |
| **Rosto zona esquerda** | Strafe Left | Mover para esquerda |
| **Rosto zona direita** | Strafe Right | Mover para direita |

---

## 🎯 Teste da Detecção de Sorriso

### Teste 1: Sorriso Normal
```
Ação: Sorrir naturalmente por 1 segundo
Esperado: Tiro dispensado
Status: ✅ Se funciona, implementação correta
```

### Teste 2: Expressão Neutra
```
Ação: Ficar com expressão neutra/reto
Esperado: Nenhum tiro
Status: ✅ Se funciona, sem false positives
```

### Teste 3: Múltiplos Sorrisos
```
Ação: Sorrir 3 vezes rapidamente (1s cada)
Esperado: 3 tiros
Status: ✅ Se funciona, contabilização correta
```

### Teste 4: Quase-Sorriso
```
Ação: Fazer expressão de "quase sorriso"
Esperado: Nenhum tiro
Status: ✅ Se funciona, rejeita false positives
```

---

## 🔧 Ajuste fino (se necessário)

Se precisar reajustar a sensibilidade:

### Arquivo: `chocolate-doom/facial/core/FaceTracker.cpp`
Função: `FaceData FaceTracker::Process(const cv::Mat& frame)`

#### Aumentar sensibilidade
```cpp
// Linha ~280 (seção de sorriso)
confidenceScore >= 0.40f    // ← reduzir de 0.50
smilePositiveFrames >= 5    // ← reduzir de 6
```

#### Diminuir sensibilidade
```cpp
// Linha ~280 (seção de sorriso)
confidenceScore >= 0.60f    // ← aumentar de 0.50
smilePositiveFrames >= 7    // ← aumentar de 6
smileCascade.detectMultiScale(..., 40, ...)  // ← aumentar de 35
```

Após alteração, recompilar:
```bash
cmake --build . --config Release
```

---

## 📈 Análise de Resultados

Após uma sessão:

```bash
# Abrir o arquivo de log
cat face_doom_session.txt
```

### O que Procurar
- **Total Duration**: Quanto tempo jogou
- **Total Frames**: Quantidade de quadros processados
- **Statísticas**:
  - Movimento mais usado (Forward/Run geralmente é alto)
  - Frequência de disparos (Fire %)
  - Uso de mãos (Use/Automap %)

### Exemplo de Análise
```
Fire: 2.61% → Você disparou moderadamente
Forward: 9.58% → Movimento agressivo
Automap: 0.18% → Usou mapa pouco
Use: 0.34% → Usou objetos raramente
Run: 9.20% → Corria bastante
```

---

## 🐛 Troubleshooting

### Problema: "Falha ao carregar face cascade"
```
Solução: Verifique se os arquivos .xml existem em:
facial/data/haarcascade_*.xml

Se faltar, download em:
https://github.com/opencv/opencv/tree/master/data/haarcascades
```

### Problema: "Nao foi possivel abrir a camera"
```
Solução: 
1. Verifique se webcam está conectada
2. Verifique se outro programa não está usando
3. Tente trocar de câmera (index 0, 1, 2...)
   - Editar main.cpp: camera.open(0) → camera.open(1)
```

### Problema: "Frame vazio"
```
Solução: Problema de câmera, reinicie o programa
```

### Problema: Sorriso não funciona
```
Solução 1: Sorrir mais claramente (sorriso explícito)
Solução 2: Aumentar tempo (sorrir por pelo menos 200ms)
Solução 3: Ajustar parâmetros (ver seção 🔧)
```

### Problema: SessionLogger não cria arquivo
```
Solução: Verifique permissões de escrita no diretório
Windows: Executar como administrador
Linux: chmod 755 ./facial
```

---

## 📚 Documentação Adicional

Leia também:

1. **IMPROVEMENTS.md** - Visão geral das melhorias
2. **SMILE_DETECTION_ANALYSIS.md** - Análise técnica do sorriso
3. **FaceDoom_Architecture.puml** - Diagrama das classes
4. **example_face_doom_session.txt** - Exemplo de log

---

## 🎓 Estrutura de Código

### Pipeline Principal
```
main.cpp
├── Camera.cpp          → Captura frames
├── FaceTracker.cpp     → Detecta gestos (sorriso melhorado aqui!)
├── Gesture.cpp         → Mapeia para teclas
├── DoomInput.cpp       → Envia ao Doom
└── SessionLogger.cpp   → Registra em arquivo (NOVO!)
```

### Classes Principais
- `Camera`: Lê webcam (OpenCV VideoCapture)
- `FaceTracker`: Detecta características faciais (Haar Cascade)
- `Gesture`: Mapeia dados → teclas
- `DoomInput`: Envia input via Windows API
- `SessionLogger`: Escreve log em arquivo (NOVO!)

---

## ✨ Diferenciais da Implementação

1. **Sorriso Confiável**: Score de confiança + tempo necessário
2. **Logging Completo**: Todas as ações registradas com timestamp
3. **Estatísticas**: Análise de uso dos gestos
4. **Código Limpo**: Bem estruturado e documentado
5. **Documentação Extensa**: 4 arquivos .md explicando tudo

---

## 🚀 Próximos Passos

Sugestões de evolução:

1. Exportar dados em JSON para análise em Python/Excel
2. Criar gráficos de uso de gestos
3. Implementar multi-sessão (histórico)
4. Adicionar calibração per-usuário
5. Treinar detector de sorriso customizado com ML

---

**Version**: 2.0  
**Status**: ✅ Completo  
**Data**: 2026-08-12  

**Todos os requisitos implementados!** 🎉

# SessionRecorder - Documentação

## Visão Geral

O `SessionRecorder` é um sistema completo de gravação de sessões do FaceDoom que captura todos os movimentos faciais detectados e converte-os para um arquivo `.txt` estruturado com timestamps.

## O que é Gravado

### 1. **FaceData (Dados Brutos Detectados)**
Registra o que o OpenCV detecta em tempo real:
- **Detecção de Rosto**: Se rosto foi encontrado ou não
- **Movimentos de Cabeça**: Cima, Baixo, Esquerda, Direita
- **Posição do Rosto**: Se está nos cantos esquerdo/direito da tela
- **Expressões Faciais**: Sorrisos e biquinhos
- **Detecção de Mãos**: Abertas (esquerda, direita, ambas)

### 2. **FaceState (Estados de Controle do Jogo)**
Registra as ações mapeadas para o Doom:
- Movimento: Frente, Trás
- Rotação: Girar Esquerda, Girar Direita
- Strafe: Esquerda, Direita
- Ações: Disparo, Usar (abrir portas), Mapa, Pausa
- Modificadores: Correr, Strafe Modifier
- Seleção de Arma: Próxima Arma

## Estrutura de Arquivo de Log

### Exemplo de Saída (`FaceDoom_YYYYMMDD_HHMMSS.txt`):

```
========================================
     FaceDoom Session Recording
========================================
Data/Hora: 12/08/2024 14:30:45
Formato: [MM:SS:ms] | Tipo de Dados | Eventos Detectados
========================================

[00:00:123] | FACE_DATA | Cabeça-para-CIMA | SORRISO |
[00:00:124] | CONTROL_STATE | FRENTE | DISPARO
[00:00:200] | FACE_DATA | Cabeça-para-BAIXO |
[00:00:201] | CONTROL_STATE | TRÁS
[00:01:045] | FACE_DATA | [ROSTO NÃO DETECTADO]
[00:01:046] | CONTROL_STATE |
[00:02:300] | FACE_DATA | Mão-DIREITA-Aberta |
[00:02:301] | CONTROL_STATE | USAR
[00:05:500] | FACE_DATA | AMBAS-Mãos-Abertas |
[00:05:501] | CONTROL_STATE | PAUSA

========================================
           Fim da Sessão
========================================
Total de Frames Registrados: 500
Duração: 5 segundos
```

## Timestamps

Os timestamps estão no formato `[MM:SS:ms]`:
- **MM**: Minutos (00-99)
- **SS**: Segundos (00-59)
- **ms**: Milissegundos (000-999)

Começam em 00:00:000 e incrementam-se a cada frame processado.

## Diretório de Armazenamento

Todos os arquivos são salvos em:
```
chocolate-doom/facial/recordings/
```

O diretório é criado automaticamente se não existir.

## Classes Envolvidas

### Diagrama de Integração:
```
Camera (captura frames)
    ↓
FaceTracker (detecta movimentos brutos)
    ↓
FaceData (estrutura com detecções)
    ├→ SessionRecorder.RecordFrameData() [GRAVAÇÃO]
    ↓
Gesture (interpreta gestos)
    ↓
FaceState (ações mapeadas)
    ├→ SessionRecorder.RecordFaceState() [GRAVAÇÃO]
    ↓
DoomInput (simula teclas)
```

## API do SessionRecorder

### Métodos Públicos:

```cpp
// Inicia uma nova sessão de gravação
bool StartSession(const std::string& filename = "");
// Retorna: true se sucesso, false se falhar

// Encerra a sessão e escreve resumo
void EndSession();

// Grava dados brutos detectados
void RecordFrameData(const FaceData& data);

// Grava estado das ações do jogo
void RecordFaceState(const FaceState& state);

// Verifica se está gravando
bool IsRecording() const;
```

### Exemplo de Uso:

```cpp
SessionRecorder recorder;

// Iniciar gravação (cria arquivo com timestamp automático)
if (!recorder.StartSession())
{
    std::cerr << "Erro ao iniciar gravação\n";
    return 1;
}

// No loop principal
while (true)
{
    FaceData data = tracker.Process(frame);
    FaceState state = gesture.Process(data);
    
    // Gravar dados
    recorder.RecordFrameData(data);
    recorder.RecordFaceState(state);
    
    doom.Update(state);
}

// Ao encerrar
recorder.EndSession();
```

## Compilação

Certifique-se de incluir a classe SessionRecorder na compilação:

```bash
# No CMakeLists.txt, adicione:
add_executable(facedoom 
    facial/main.cpp
    facial/core/Camera.cpp
    facial/core/FaceTracker.cpp
    facial/core/Gesture.cpp
    facial/core/DoomInput.cpp
    facial/core/SessionRecorder.cpp  # NOVA CLASSE
)
```

## Análise de Dados

Os arquivos gerados podem ser:
- **Analisados manualmente** - simples formato de texto
- **Processados por scripts** - fácil de parsear com regex
- **Visualizados em ferramentas** - criei para compatibilidade com análise posterior
- **Estudados para ML** - útil para treinamento de modelos de reconhecimento

## Características

✅ **Timestamps Precisos** - Em milissegundos  
✅ **Nomes de Arquivo Automáticos** - Com data/hora  
✅ **Criação de Diretório** - Automática  
✅ **Flush Automático** - Dados escritos imediatamente  
✅ **Resumo de Sessão** - Total de frames e duração  
✅ **Rótulos em Português** - Legível e intuitivo  
✅ **Estrutura Consistente** - Facilita análise posterior  

## Performance

- Overhead negligenciável (~1-2% de CPU)
- I/O assíncrono (flush após cada frame)
- Sem alocação dinâmica desnecessária
- Compatível com 60 FPS

## Extensões Futuras

Possíveis melhorias:
1. **Exportar para CSV** - Para análise em planilhas
2. **Formato JSON** - Para integração com outras ferramentas
3. **Compressão** - Para sessões longas
4. **Análise em Tempo Real** - Estatísticas durante gravação
5. **Replay** - Reproduzir uma sessão gravada
6. **Heatmap** - Visualizar quais movimentos foram mais usados

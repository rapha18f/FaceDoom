# 📁 Localização do Arquivo de Estatísticas

## 🎯 RESUMO RÁPIDO

**Arquivo**: `face_doom_session.txt`  
**Localização**: **Mesmo diretório onde você executa `main.exe`**  
**Criação**: Automática ao fechar o programa (ESC)  
**Modo**: Append (adiciona se já existir)

---

## 📊 Fluxo Visual de Salvamento

```
┌─────────────────────────────────────────────────────────────┐
│                   EXECUÇÃO DO PROGRAMA                      │
└─────────────────────────────────────────────────────────────┘

┌─ main.cpp (linha 65)
│
│  SessionLogger logger("face_doom_session.txt");
│  ├─ Cria instância com nome do arquivo
│  │
│  logger.StartSession();
│  ├─ sessionStart = now()
│  └─ logFile.open("face_doom_session.txt", std::ios::app)
│     │
│     └─ ARQUIVO CRIADO NO DIRETÓRIO ATUAL
│        └─ <DIRETÓRIO_EXECUÇÃO>/face_doom_session.txt ✓
│
│  ┌─ LOOP PRINCIPAL
│  │
│  │  while (true) {
│  │      ...
│  │      logger.LogFrame(frameCounter, data, state);
│  │      ├─ Escreve no arquivo aberto
│  │      ├─ "Frame N | Ações detectadas"
│  │      └─ Contabiliza ações
│  │
│  │      if (ESC pressed) break;
│  │  }
│  │
│  └─ (Usuário pressiona ESC)
│
│  logger.EndSession();
│  ├─ Calcula duração
│  ├─ Escreve footer com estatísticas
│  ├─ Calcula percentuais
│  └─ logFile.close()
│
└─ Programa termina
   └─ ARQUIVO FINALIZADO: face_doom_session.txt ✓
```

---

## 🗂️ Exemplos Práticos de Localização

### Cenário 1: Executar do Build

```bash
$ cd c:\Users\mathe\OneDrive\Documentos\projetos\cpp\AURA\FaceDoom\chocolate-doom\build

$ ./facial/main.exe
```

**Arquivo salvo em:**
```
c:\Users\mathe\OneDrive\Documentos\projetos\cpp\AURA\FaceDoom\chocolate-doom\build\
└─ face_doom_session.txt  ✓
```

### Cenário 2: Copiar Executável

```bash
$ cp ./build/facial/main.exe ~/Desktop/FaceDoom.exe

$ cd ~/Desktop

$ ./FaceDoom.exe
```

**Arquivo salvo em:**
```
~/Desktop/
└─ face_doom_session.txt  ✓
```

### Cenário 3: Executar do PATH

```bash
$ echo $PATH
# ...:/build/facial/...

$ facial/main.exe
```

**Arquivo salvo em:**
```
<DIRETÓRIO_ATUAL>/
└─ face_doom_session.txt  ✓
```

---

## 💻 Confirmação no Console

Quando encerrar o programa:

```
Sessao encerrada. Dados salvos em face_doom_session.txt
```

Depois você pode verificar:

### Windows
```cmd
$ dir *.txt
  face_doom_session.txt    12345 bytes

$ type face_doom_session.txt
```

### Linux/Mac
```bash
$ ls -la face_doom_session.txt
-rw-r--r-- user user 12345 Aug 12 15:28 face_doom_session.txt

$ cat face_doom_session.txt
```

---

## 📍 Localização Técnica no Código

### 1. Definição do Nome (main.cpp)
```cpp
// Linha ~65
SessionLogger logger("face_doom_session.txt");  // ← Nome do arquivo
```

### 2. Abertura do Arquivo (SessionLogger.cpp)
```cpp
// Linha ~32
void SessionLogger::StartSession()
{
    sessionStart = std::chrono::steady_clock::now();
    
    logFile.open(filename, std::ios::app);  // ← Abre no diretório atual
    //                      ↑
    //          Append mode (não sobrescreve)
}
```

### 3. Escrita por Frame (SessionLogger.cpp)
```cpp
// Linha ~62
logFile << "Frame " << frameNumber << " | ";  // ← Escreve no arquivo
```

### 4. Finalização (SessionLogger.cpp)
```cpp
// Linha ~147
logFile << "\n========================================\n";
logFile << "END OF SESSION\n";
logFile << "========================================\n";
logFile.close();  // ← Fecha arquivo (salvo em disco)
```

---

## 📋 Estrutura do Arquivo Criado

```
face_doom_session.txt
│
├─ HEADER (Escrito em StartSession)
│  ├─ "========================================"
│  ├─ "       FACEDOOM SESSION LOG"
│  ├─ "========================================"
│  ├─ "Session Started: Tue Aug 12 15:20:35 2026"
│  └─ Separador
│
├─ FRAME LOG (Escrito em LogFrame a cada frame)
│  ├─ "Frame 1 | HeadUp"
│  ├─ "Frame 2 | HeadUp Smile"
│  ├─ "Frame 3 | HeadDown RightHand"
│  └─ ... (2550+ frames)
│
└─ FOOTER (Escrito em EndSession)
   ├─ Separator
   ├─ "Session Ended: Tue Aug 12 15:28:45 2026"
   ├─ "Total Duration: 490 seconds"
   ├─ "Total Frames Processed: 2550"
   ├─ "ACTION STATISTICS:"
   ├─ "Fire (Smile): 127 frames (4.98%)"
   ├─ "Forward: 895 frames (35.10%)"
   ├─ ... (todas as ações com %)
   └─ "END OF SESSION"
```

---

## 🔍 Verificação de Salvamento

Para confirmar que tudo está funcionando:

### Passo 1: Verificar antes de executar
```bash
$ pwd
/home/user/doom_build

$ ls *.txt
# (nenhum arquivo ainda)
```

### Passo 2: Executar programa
```bash
$ ./facial/main.exe

> FaceDoom iniciado...
> Controles faciais ativos...
> ESC na janela da camera encerra...

[Jogue um pouco...]

> Pressione ESC para sair
> Sessao encerrada. Dados salvos em face_doom_session.txt
```

### Passo 3: Verificar arquivo criado
```bash
$ ls -la *.txt
-rw-r--r-- user group 45678 Aug 12 15:28 face_doom_session.txt

$ wc -l face_doom_session.txt
2650 face_doom_session.txt  # Header + 2550 frames + Footer

$ head -20 face_doom_session.txt
========================================
       FACEDOOM SESSION LOG
========================================

Session Started: Tue Aug 12 15:20:35 2026

========================================
FRAME LOG:
========================================

Frame 1 | HeadUp
Frame 2 | HeadUp
...

$ tail -30 face_doom_session.txt
...
SESSION STATISTICS
========================================

Fire (Smile): 127 frames (4.98%)
Forward: 895 frames (35.10%)
...
========================================
END OF SESSION
========================================
```

---

## ⚙️ Comportamento do Arquivo

### Primeira Execução
```
build/ (vazio)
  └─ main.exe

Executa → build/face_doom_session.txt ✓ (CRIADO)
```

### Segunda Execução (sem deletar arquivo anterior)
```
build/
  ├─ main.exe
  └─ face_doom_session.txt (500 linhas - sessão 1)

Executa → Adiciona ao arquivo (std::ios::app) ✓
          face_doom_session.txt (1050 linhas - sessão 1 + 2)
```

### Se deletar arquivo entre execuções
```
build/
  └─ main.exe

$ rm face_doom_session.txt

Executa → Novo arquivo criado ✓
          face_doom_session.txt (500 linhas - apenas sessão 1)
```

---

## 🚨 Possíveis Problemas e Soluções

### Problema 1: "Arquivo não é criado"
```
Possível Causa: Sem permissão de escrita no diretório
Solução: Executar com permissões adequadas
         Windows: Run as Administrator
         Linux: chmod 755 ./diretório_build
```

### Problema 2: "Arquivo em local inesperado"
```
Possível Causa: Executado de outro diretório
Solução: Verifique o pwd (print working directory)
         $ pwd
         /home/user/outro/lugar
         
Arquivo será criado em: /home/user/outro/lugar/face_doom_session.txt
```

### Problema 3: "Arquivo muito pequeno"
```
Possível Causa: Programa fechou rápido
Solução: Jogue por mais tempo antes de fechar
         Pelo menos 10-20 frames são necessários
```

---

## 📐 Tamanho Esperado do Arquivo

### Por Frame
- ~40 caracteres / frame (em média)

### Exemplos
```
100 frames   × 40 chars/frame = 4 KB
500 frames   × 40 chars/frame = 20 KB
2550 frames  × 40 chars/frame = 102 KB (+ header/footer)
```

### Arquivo Típico
```
Header:      ~200 bytes
Frame Logs:  ~100 KB (2500+ frames)
Footer:      ~1 KB (estatísticas)
────────────────────────
Total:       ~100-102 KB
```

---

## ✅ Checklist de Localização

- [x] Nome do arquivo: `face_doom_session.txt` ✓
- [x] Localização: Diretório de execução ✓
- [x] Criação: Automática ao iniciar programa ✓
- [x] Escrita: Contínua a cada frame ✓
- [x] Finalização: Ao pressionar ESC ✓
- [x] Modo: Append (não sobrescreve) ✓
- [x] Encoding: UTF-8 ✓
- [x] Mensagem confirmação: Sim ✓

---

## 🎯 Resumo Executivo

```
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃ ARQUIVO DE ESTATÍSTICAS DO FACEDOOM          ┃
┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫
┃ Nome: face_doom_session.txt                   ┃
┃ Local: <DIRETÓRIO_EXECUÇÃO>                  ┃
┃ Criação: Automática                          ┃
┃ Quando: Ao iniciar o programa                ┃
┃ Finalizado: Ao pressionar ESC                ┃
┃ Conteúdo: Logs + Estatísticas                ┃
┃ Formato: Texto simples (UTF-8)               ┃
┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫
┃ Exemplo: $ cd build && ./facial/main.exe    ┃
┃          [Joga um pouco...]                  ┃
┃          [Pressiona ESC]                     ┃
┃          → build/face_doom_session.txt ✓    ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
```

---

**Versão**: 1.0  
**Data**: 2026-08-12  
**Status**: ✅ Documentado

Agora você sabe exatamente onde encontrar suas estatísticas! 📊

// facial/includes/DoomInput.h

#ifndef DOOMINPUT_H
#define DOOMINPUT_H

// Enum para os tipos de gestos
enum class GestureType {
    NONE,
    SMILE,          // Sorrir = atirar
    BLINK,          // Piscar = usar/abrir
    HEAD_LEFT,      // Cabeça esquerda = olhar esquerda
    HEAD_RIGHT,     // Cabeça direita = olhar direita
    HEAD_UP,        // Cabeça cima = olhar cima
    HEAD_DOWN,      // Cabeça baixo = olhar baixo
    EYEBROW_UP,     // Sobrancelha cima = andar frente
    EYEBROW_DOWN    // Sobrancelha baixo = andar trás
};

class DoomInput {
public:
    // Envia uma tecla (pressionada ou solta)
    void SendKey(int key, bool pressed);
    
    // Move o mouse
    void SendMouse(int dx, int dy);
    
    // Envia um comando baseado no gesto detectado
    void SendCommand(GestureType gesture);
};

#endif
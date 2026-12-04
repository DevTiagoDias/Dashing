# Expedição na Ilha dos Algoritmos

Trabalho Final de **INF01202 - Algoritmos e Programação (UFRGS)**.

## Integrantes
- Tiago Dias da Costa - Cartão: 00609121
- Pedro Henrique Moraes de Rodrigues - Cartão:
## Interface Escolhida e Compilação
- **Interface:** Raylib (Anexo B)
- **Tamanho mínimo de janela:** Calculado dinamicamente conforme o mapa (mínimo de 660x546 px para `mapas/mapa1.txt`; até ~1160x750 px para o limite 20x40).

## Comando de compilação (Linux / WSL / Windows)
```bash
gcc -std=c11 -Wall -Wextra -o jogo src/*.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```
### Ou
```bash
make
``` 

## Como executar

- **Executa com o mapa padrão (mapas/mapa1.txt)**
```bash
./jogo
```
- **Executa com um mapa alternativo passado por argumento**
```bash
./jogo mapas/outro_mapa.txt
```
## Teclas de Comando
Todas as letras de comando são aceitas em maiúscula e minúscula:

- **Setas (↑, ↓, ←, →) ou W, A, S, D: movimentam o personagem nas quatro direções.**

- **Q: encerra a partida atual por desistência e abre a tela de fim de jogo.**

- ### Na tela de fim de jogo:
    
    >**R: reinicia a partida do zero, recarregando o mapa do arquivo.**
    
    >**Q: fecha o jogo normalmente.**
    
    >**Outras teclas são ignoradas.**

## Efeitos dos Símbolos e Eventos
Cada cristal ou evento é ativado uma única vez e a casa passa a ser caminho livre (.):
- **P**: posição inicial do jogador (convertida em . após a leitura; o jogador é desenhado por cima da matriz).
- ***.*** : caminho livre.
- **#**: obstáculo intransponível.
- **C (Cristal)**: adiciona +1 cristal ao contador.
- **R (Recuperação)**: adiciona +5 de energia.
- **A (Armadilha)**: remove -3 de energia (a energia nunca fica negativa; o mínimo é 0).
- **E (Relíquia Ancestral — evento da dupla)**: concede +1 cristal bônus.
- **S (Saída)**: encerra a partida com vitória se o jogador tiver atingido o mínimo de cristais; caso contrário, informa quantos cristais faltam e a partida continua.
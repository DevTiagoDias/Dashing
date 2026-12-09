# Expedição na Ilha dos Algoritmos

Trabalho Final da disciplina **INF01202 — Algoritmos e Programação** (Instituto de Informática — UFRGS).

- **Autor:** Tiago Dias da Costa — Cartão UFRGS: 00609121
- **Modalidade:** Desenvolvimento Individual (dupla desfeita, comunicado previamente aos professores)
- **Interface escolhida:** Raylib (Anexo B)

---

## 1. Visão Geral

*Expedição na Ilha dos Algoritmos* é um jogo de exploração por turnos desenvolvido em **C (C11)** com interface gráfica em **Raylib**. O jogador atravessa um mapa carregado de arquivo texto, desvia de obstáculos, interage com eventos de uso único e coleta o mínimo de cristais exigido para alcançar a saída (`S`) antes que a energia chegue a zero.

---

## 2. Compilação e Execução

### Compilação

O projeto inclui um `Makefile` multiplataforma (Linux, WSL e Windows via MSYS2 UCRT64) e também pode ser compilado diretamente pelo comando oficial do enunciado:

**Linux / WSL (comando oficial):**
```bash
gcc -std=c11 -Wall -Wextra -Isrc -o jogo src/*.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

**macOS (Homebrew):**
```bash
gcc -std=c11 -Wall -Wextra -Isrc -o jogo src/*.c $(pkg-config --cflags --libs raylib)
```

**Windows (MSYS2 UCRT64):**
```bash
gcc -std=c11 -Wall -Wextra -Isrc -o jogo.exe src/*.c -lraylib -lopengl32 -lgdi32 -lwinmm
```

**Via `Makefile`:**
```bash
make          # compila o executavel
make run      # compila e executa com o mapa padrao (mapas/mapa1.txt)
make check    # compila do zero com -Wall -Wextra -Werror (verificacao R12)
make clean    # remove build/ e o executavel
```

### Execução

Por padrão, o jogo carrega `mapas/mapa1.txt`. Também é possível passar qualquer arquivo de mapa válido como argumento de linha de comando:

```bash
./jogo                    # Linux/macOS (mapa padrao: mapas/mapa1.txt)
./jogo mapas/mapa2.txt    # Linux/macOS (mapa customizado)

./jogo.exe                # Windows MSYS2 (mapa padrao)
./jogo.exe mapas/mapa2.txt
```

---

## 3. Tamanho da Janela (R16)

Na interface Raylib, o tamanho da janela é calculado automaticamente em `larguraJanela()` e `alturaJanela()` (`src/render.c`) de acordo com as dimensões do mapa carregado, reservando espaço inferior para o painel de status, mensagens e legenda textual:

- **Mapa padrão (`8x16` / `10x16`):** janela aproximada de `608 x 490` px (casas de 36 px).
- **Mapa maior (`16x30` — `mapas/mapa2.txt`):** janela aproximada de `820 x 560` px (casas de 26 px).
- **Limite máximo permitido (`20x40`):** janela aproximada de `1080 x 670` px. Recomenda-se resolução mínima de tela de **1280 x 720** para mapas no limite máximo.

---

## 4. Controles

As letras de comando são aceitas tanto em maiúscula quanto em minúscula:

| Tecla | Ação |
| :--- | :--- |
| `Seta Cima` ou `W` / `w` | Mover para cima |
| `Seta Baixo` ou `S` / `s` | Mover para baixo |
| `Seta Esquerda` ou `A` / `a` | Mover para a esquerda |
| `Seta Direita` ou `D` / `d` | Mover para a direita |
| `Q` / `q` | Desistir da partida (durante o jogo) ou Sair (na tela final) |
| `R` / `r` | Jogar novamente (na tela final) |

*(A tecla `ESC` foi desativada via `SetExitKey(KEY_NULL)` para evitar encerramento acidental; fechar a janela pelo botão `X` encerra o programa de forma limpa.)*

---

## 5. Elementos do Mapa e Efeitos dos Eventos

Cada movimento válido consome **1 de energia** e soma **1 turno**. Movimentos inválidos (obstáculo `#`, limite do mapa ou tecla desconhecida) exibem uma mensagem e não alteram posição, energia ou turnos.

| Símbolo | Elemento | Efeito |
| :--- | :--- | :--- |
| `P` | Posição inicial | Define a posição inicial do jogador; a casa vira `.` na matriz. |
| `.` | Caminho livre | Permite passagem livre. |
| `#` | Obstáculo | Bloqueia a passagem do jogador. |
| `C` | Cristal | Concede **+1 cristal** e vira `.` (uso único). |
| `R` | Recuperação | Restaura **+5 de energia** e vira `.` (uso único). |
| `A` | Armadilha | Remove **-3 de energia** (mínimo `0`, nunca negativa) e vira `.` (uso único). |
| `E` | Relíquia (Evento) | Concede **+1 cristal** extra e vira `.` (uso único). |
| `S` | Saída | **Vitória** se `cristais >= minimoCristais`; caso contrário, informa quantos cristais faltam e a partida continua. |

**Ordem de verificação após movimento válido:** (1) mover, descontar 1 de energia e somar 1 turno → (2) aplicar efeito da casa → (3) verificar vitória → (4) verificar derrota (`energia <= 0`).

---

## 6. Arquitetura e Organização em Módulos

Todo o projeto foi desenvolvido individualmente, mantendo separação modular estrita em `src/`:

| Arquivo(s) | Responsabilidade |
| :--- | :--- |
| `src/jogo.h` | Constantes globais, códigos de estado e definição da `struct Jogo` (com *include guard*). |
| `src/main.c` | Inicialização da janela Raylib, carregamento do mapa, laço externo de replay e laço interno de turnos. |
| `src/mapa.h`, `src/mapa.c` | Leitura e validação de arquivos de mapa, *Flood Fill* recursivo e validação de movimentos/colisões. |
| `src/jogador.h`, `src/jogador.c` | Ponte entre o loop de quadros da Raylib e o modelo de turnos (`esperarTecla`, `esperarAcaoFinal`) e deslocamento (`moverJogador`). |
| `src/eventos.h`, `src/eventos.c` | Processamento das casas (`C`, `R`, `A`, `E`, `S`), energia não negativa e detecção de vitória/derrota. |
| `src/ranking.h`, `src/ranking.c` | Cálculo de pontuação e persistência do Top 5 de vitórias em `ranking.txt`. |
| `src/render.h`, `src/render.c` | Cálculo da janela, desenho da grade, jogador, painel de status, legenda textual e tela de fim de jogo. |

---

## 7. Extensões Implementadas

1. **Validação de Alcançabilidade por Recursão (*Flood Fill*):** ao carregar o mapa, `validarAlcancabilidade()` executa `floodFill()` a partir de `P` e rejeita mapas cuja saída `S` ou o mínimo de cristais exigido não sejam alcançáveis.
2. **Sistema de Pontuação e Ranking Persistente (Top 5):** na vitória, a pontuação é calculada por `500 + cristais * 100 + energia * 15 - turnos * 5` (mínimo `0`); em derrota/desistência, `cristais * 50`. Vitórias entram no Top 5 ordenado (maior pontuação, desempate por menor número de turnos), salvo em `ranking.txt` e exibido na tela final.
3. **Múltiplos Mapas:** além de `mapas/mapa1.txt`, o repositório inclui `mapas/mapa2.txt` (`16x30`, energia `60`, mínimo `5` cristais) para demonstrar o redimensionamento automático da janela e a variação de dificuldade.

---

## 8. Limitações Conhecidas

- A janela é dimensionada uma única vez na inicialização com base no mapa carregado e não é redimensionável manualmente durante a partida.
- O arquivo `ranking.txt` é gravado no diretório de trabalho atual em formato texto simples.
- Mapas fora das dimensões permitidas (`6x8` até `20x40`) ou com `S` / cristais inacessíveis são recusados antes da abertura da janela, conforme validação obrigatória.

---

## 9. Caminho de Vitória (`mapas/mapa1.txt`)

Para o mapa `8x16` (`energia = 35`, `minimoCristais = 3`), uma sequência válida de vitória é:

1. **4x Baixo** (`S`): coleta o primeiro `C` em `(5, 1)` → Cristais: `1/3`, Energia: `31`, Turnos: `4`.
2. **3x Direita** (`D`): ativa a Relíquia `E` em `(5, 4)` (+1 cristal) → Cristais: `2/3`, Energia: `28`, Turnos: `7`.
3. **3x Direita** (`D`), **1x Baixo** (`S`), **2x Direita** (`D`), **1x Cima** (`W`), **2x Direita** (`D`): coleta o cristal `C` em `(5, 11)` → Cristais: `3/3` (saída liberada), Energia: `19`, Turnos: `16`.
4. **1x Direita** (`D`), **1x Baixo** (`S`), **2x Direita** (`D`), **1x Cima** (`W`): passa por `C` em `(6, 13)` (`4/3`) e alcança a saída `S` em `(5, 14)` → **VITÓRIA** com **14 de energia restante** em **21 turnos**.

---

## 10. Testes Mínimos (Seção 12)

| Caso | Ação Executada | Resultado Obtido | Status |
| :--- | :--- | :--- | :--- |
| Carregamento do mapa | Executar `./jogo` com `mapas/mapa1.txt` e `mapas/mapa2.txt` | Mapa, jogador, HUD e legenda renderizados corretamente | OK |
| Arquivo ausente | Executar `./jogo mapas/nao_existe.txt` | Mensagem clara exibida no terminal; encerramento controlado | OK |
| Arquivo malformado | Testar linha curta, símbolo inválido, dois `P` e saída cercada por `#` | Erro específico reportado (incluindo *Flood Fill*); encerra sem travar | OK |
| Espaço de tela (R16) | Carregar mapas `8x16` e `16x30` na Raylib | Janela dimensionada automaticamente para comportar mapa e painel | OK |
| Movimento bloqueado | Tentar mover contra `#` | Posição, energia e turnos inalterados; mensagem de bloqueio exibida | OK |
| Limite do mapa | Tentar sair das bordas da matriz | Posição, energia e turnos inalterados; mensagem de limite exibida | OK |
| Coleta de cristal | Entrar em `C` | Contador de cristais aumenta; casa vira `.` | OK |
| Evento positivo | Entrar em `R` | Energia aumenta em `+5`; mensagem exibida; casa vira `.` | OK |
| Evento negativo | Entrar em `A` (inclusive com energia `< 3`) | Energia diminui em `-3` sem ficar negativa; casa vira `.` | OK |
| Evento consumido | Retornar a uma casa onde havia `C`, `R`, `A` ou `E` | Nenhum efeito novo aplicado | OK |
| Saída sem requisito | Entrar em `S` com cristais abaixo do mínimo | Partida continua; informa quantos cristais faltam; `S` preservado | OK |
| Vitória | Entrar em `S` com cristais suficientes | Tela final exibe **VITÓRIA!**, pontuação e Top 5 atualizado | OK |
| Derrota | Esgotar a energia até `0` | Tela final exibe **DERROTA** com resumo da partida | OK |
| Desistência | Pressionar `Q` ou `q` durante a partida | Tela final exibe **EXPEDICAO ABANDONADA** | OK |
| Jogar novamente | Pressionar `R` ou `r` na tela final (após testar outras teclas ignoradas) | Mapa recarregado do arquivo; energia, cristais, turnos e posição reiniciados | OK |
| Sair | Pressionar `Q` ou `q` na tela final | Janela Raylib fechada e programa encerrado normalmente | OK |
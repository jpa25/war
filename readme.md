# ⚔️ War Estruturado - Projeto Acadêmico (Nível Mestre)

Este projeto foi desenvolvido como parte da avaliação prática da disciplina de **Linguagem C** da faculdade **Estácio**.

O objetivo foi criar uma simulação do jogo de tabuleiro *War*, evoluindo de um sistema estático para um sistema complexo utilizando alocação dinâmica de memória, manipulação de ponteiros e lógica de missões estratégicas.

## 🎯 Objetivo do Projeto

Implementar um jogo de estratégia em turnos onde o jogador deve gerenciar exércitos, atacar territórios inimigos e cumprir uma **missão secreta** sorteada aleatoriamente no início da partida.

## 🛠️ Competências Técnicas Desenvolvidas

Este software demonstra o domínio dos seguintes conceitos da Linguagem C:

* **Estruturas de Dados (`struct`):** Modelagem de entidades complexas (Territórios).
* **Alocação Dinâmica (`calloc` / `malloc`):** Gerenciamento eficiente de memória para criar mapas de tamanho variável e armazenar strings dinâmicas.
* **Ponteiros:** Manipulação direta de endereços de memória para passagem de parâmetros por referência e otimização do código.
* **Algoritmos de Jogo:** Lógica de sorteio (`rand`), validação de regras de negócio e verificação de condições de vitória.
* **Modularização:** Código organizado em funções específicas (Single Responsibility Principle).

## 🚀 Funcionalidades do Jogo

1.  **Configuração Dinâmica:** O usuário define o tamanho do mapa (quantidade de territórios).
2.  **Cadastro de Territórios:** Definição de nome, cor do exército e quantidade inicial de tropas.
3.  **Sorteio de Missão:** O jogo atribui automaticamente um objetivo secreto ao jogador (ex: "Destruir o exército Verde" ou "Conquistar 3 territórios").
4.  **Sistema de Batalha:**
    * Simulação de dados (D6) para ataque e defesa.
    * Atualização automática de posse do território em caso de vitória.
    * Redistribuição de tropas pós-batalha.
5.  **Verificação de Vitória:** O sistema checa a cada rodada se a missão secreta foi cumprida.

## 📋 Como Compilar e Executar

Para rodar este projeto, você precisará de um compilador C (como GCC ou MinGW).

### Passo a Passo:

1.  Clone este repositório ou baixe o arquivo `war.c`.
2.  Abra o terminal na pasta do projeto.
3.  Compile o código:
    ```bash
    gcc war.c -o war
    ```
4.  Execute o jogo:
    * **Windows:** `war.exe`
    * **Linux/Mac:** `./war`

## 🧠 Estrutura do Código

O projeto gira em torno da struct principal:

```c
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;
```

E das funções principais de lógica:
* `atribuirMissao()`: Gerencia a memória para a string da missão e realiza o sorteio.
* `atacar()`: Resolve a lógica matemática da batalha.
* `verificarMissao()`: O "cérebro" do jogo que analisa o estado atual do mapa para decidir se o jogador venceu.

## 🛡️ Tratamento de Memória

O projeto segue boas práticas de engenharia de software, garantindo que toda memória alocada dinamicamente seja liberada ao final da execução através da função `liberarMemoria()`, evitando *memory leaks*.

---

**Desenvolvido por:**
* **Nome:** João Paulo Melo Amorim
* **Matrícula:** 2025.03.20883-2
* **Instituição:** Estácio
* **Curso:** Análise e Desenvolvimento de Sistemas

---
*Projeto educacional sem fins lucrativos.*
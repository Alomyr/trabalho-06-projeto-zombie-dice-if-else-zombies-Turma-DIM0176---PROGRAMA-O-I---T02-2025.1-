
<img src="./pins/image.png">

# Versão Terminal

![Visual Studio Code](https://img.shields.io/badge/Visual%20Studio%20Code-0078d7.svg?style=for-the-badge&logo=visual-studio-code&logoColor=white)![C++](https://img.shields.io/badge/c++-%2300599C.svg?style=for-the-badge&logo=c%2B%2B&logoColor=white)![Git](https://img.shields.io/badge/git-%23F05033.svg?style=for-the-badge&logo=git&logoColor=white)![GitHub](https://img.shields.io/badge/github-%23121011.svg?style=for-the-badge&logo=github&logoColor=white)

Bem-vindo ao **Zombie Dice**, um jogo de dados divertido onde você é um zumbi faminto em busca de cérebros! Esta é uma implementação do jogo em C++, executada no terminal, utilizando programação orientada a objetos e máquina de estados.

---

## 🎯 Objetivo do Jogo

O objetivo é ser o zumbi que consegue **coletar mais cérebros** sem ser alvejado com 3 tiros no mesmo turno. Você compete contra outros zumbis (jogadores), revezando as rodadas até que alguém atinja a quantidade de cérebros definida para vencer.

## 🎯 Informações do Projeto
- **Nome do Projeto:** Zombie Dice (Versão Terminal)
- **Descrição:** Implementação do jogo Zombie Dice utilizando C++, seguindo princípios de programação orientada a objetos, com máquina de estados, sistema de jogadores e rolagem de dados.
- **Objetivo:** Projeto desenvolvido para fins educacionais na disciplina de Programação 1.

| Regras                               | Description                                                                                                                                                                           |
| ----------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| <img src="./pins/1.jpeg" width="600"> | regras em Portuques                                                                               |
| <img src="./pins/Screenshot 2025-06-20 140713.png" width="600"> | regras em ingles                     |

---

## 🚀 Funcionalidades
- 🎲 Sistema de rolagem de dados com 3 tipos de dados (verde, amarelo e vermelho).
- 👣 Sistema de fuga, tiro e cérebro baseado nas faces dos dados.
- 🔁 Máquina de estados controlando todo o fluxo do jogo.
- 👥 Suporte a múltiplos jogadores local no mesmo terminal.
- 💥 Sistema de empate quando mais de um jogador atinge a condição de vitória no mesmo turno.
- 🖥️ Executável via terminal.


---

## ⚙️ Instalação e Execução

### 🔧 Pré-requisitos
- Compilador C++ (`g++`)
- Terminal Linux, Windows ou WSL

### 🚀 Compilar
Acesse a pasta `src` no terminal e execute:
```bash
g++ *. -o zdie

```
### 🚀 Executar
```
./zdie configuration_file_for_the_game.ini
```

---

## 🗂️ Estrutura do Projeto
```
├── src/
│   ├── cartela.cpp
│   ├── cartela.hpp
│   ├── player.cpp
│   ├── player.hpp
│   ├── game_controller.cpp
│   ├── game_controller.hpp
│   ├── player_actions.cpp
│   ├── state_machine.cpp
│   ├── internal_functions.cpp
│   ├── zdie.cpp
│   ├── zdie.hpp
│   └── main.cpp
├── autor.md
└── README.md
```
<img src="./pins/Zombie Dice - Diagrama de Classes.drawio.png" width="600">

# 👤 Autor
### Identificação Pessoal

- **Nome:**
    
    Jamilly Emilly da Silva Campelo 

    Matheus Vinicius Silva Freire de Castro

- **E-mail:** 

     jamilly.s.campelo@gmail.com  
     
     matheuscastro11213@gmail.com

- **Instituição:** Universidade Federal do Rio Grande do Norte (UFRN)
- **Curso:** TI
- **Período:** [2025.1]


### Turma: DIM0176 - PROGRAMAÇÃO I - T02 (2025.1)
---

---

## 👨‍🏫 Orientador
- **Nome:** Selan Rodrigues dos Santos
- **E-mail:** selan.santos@ufrn.br
- **Departamento:** Departamento de Informática e Matemática Aplicada (DIMAp)

---

## 🛠️ Tecnologias e Ferramentas Utilizadas
- Linguagem C++
- Compilador: `g++`
- Sistema operacional: Linux (Ubuntu) / Windows
- Terminal para execução

---

## 😵 Dificuldades Encontradas
As maiores dificuldades encontradas nesse projeto foram a Arquitetura Game Loop e a modelagem da máquina de estados.
Além disso, a organização do projeto em classes também foi desafiador.

---

## 💡 Observações
Este projeto é parte de um trabalho acadêmico e pode ser expandido futuramente para conter uma interface gráfica, além da versão terminal.


<img src="./pins/WhatsApp Image 2025-06-20 at 3.02.32 PM.jpeg" width="600">


![Godot Engine](https://img.shields.io/badge/GODOT-%23FFFFFF.svg?style=for-the-badge&logo=godot-engine)

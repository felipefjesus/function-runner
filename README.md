<div align="center">

# Function Runner — Graph Parkour

**Projete funções matemáticas em tempo real para guiar o robô pelo laboratório!**

[![Linguagem C](https://img.shields.io/badge/Linguagem-C-00599C?style=for-the-badge&logo=c&logoColor=white)](#arquitetura-do-projeto)
[![Allegro 5](https://img.shields.io/badge/Biblioteca-Allegro%205.2-2E8B57?style=for-the-badge)](#como-compilar-a-partir-do-código-fonte)
[![Plataforma](https://img.shields.io/badge/Plataforma-Windows%20x64-0078D6?style=for-the-badge&logo=windows&logoColor=white)](#instalação-rápida-windows)
[![Versão](https://img.shields.io/badge/Versão-v1.0.0-F5C542?style=for-the-badge)](#instalação-rápida-windows)

<br />

[![Baixar Instalador Windows (.msi)](https://img.shields.io/badge/⬇%20BAIXAR%20INSTALADOR%20WINDOWS-InstaladorFunctionRunner.msi%20(4.6%20MB)-2EA043?style=for-the-badge)](https://github.com/felipefjesus/function-runner/raw/main/release/InstaladorFunctionRunner.msi)

<br />

<img src="docs/screenshots/menu_principal.png" alt="Tela inicial do Function Runner" width="760" />

</div>

---

## Sobre o Projeto

**Function Runner (Graph Parkour)** é um jogo educativo de plataforma 2D desenvolvido em **C** com a biblioteca **Allegro 5** como **Projeto Integrador II** do curso de **Ciência da Computação**.

Em cada sala do laboratório, há um vão sobre um tanque de ácido separando a plataforma inicial da porta `EXIT`. Para atravessar, o jogador precisa ir até a estação do lápis, ajustar os coeficientes de uma função matemática ($f(x)$) no plano cartesiano e solidificar o gráfico como uma rampa física por onde o robô corre e salta — respeitando inclinação máxima, gravidade, obstáculos e o cronômetro regressivo.

---

## Instalação Rápida (Windows)

Não é necessário instalar o Visual Studio nem o Allegro para jogar. O instalador oficial já empacota o executável compilado em `Release x64`, todas as DLLs do Allegro 5.2, runtime C e a pasta `assets/` completa:

1. Baixe o instalador oficial clicando aqui: **[InstaladorFunctionRunner.msi](https://github.com/felipefjesus/function-runner/raw/main/release/InstaladorFunctionRunner.msi)** *(também disponível em [`release/InstaladorFunctionRunner.msi`](release/InstaladorFunctionRunner.msi))*.
2. Execute o assistente de instalação `.msi` (não exige privilégios de administrador — instala em `%LOCALAPPDATA%\EFM SOFTWARE DEVELOPMENT\Function Runner` para salvar seus recordes localmente e pode ser desinstalado em *Configurações → Aplicativos*).
3. Abra o **Function Runner** pelo atalho criado no Menu Iniciar ou na Área de Trabalho e jogue!

---

## Visuais do Jogo

<table>
  <tr>
    <td align="center" width="50%">
      <img src="docs/screenshots/menu_principal.png" alt="Menu Principal e Hi-Score" width="100%" />
      <br />
      <sub><b>Menu Principal</b> — acesso rápido às fases, instruções e resumo do Hi-Score total</sub>
    </td>
    <td align="center" width="50%">
      <img src="docs/screenshots/gameplay_modal.png" alt="Fase 2 com Janela Modal aberta" width="100%" />
      <br />
      <sub><b>Janela Modal & Prévia em Tempo Real</b> — ajuste de coeficientes via teclado ou mouse com prévia tracejada</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <img src="docs/screenshots/gameplay_fase4.png" alt="Fase 4 Função Senoidal em ação" width="100%" />
      <br />
      <sub><b>Fase 4 (Função Senoidal)</b> — curva solidificada desviando do bloco elétrico no teto e dos espinhos</sub>
    </td>
    <td align="center" width="50%">
      <img src="docs/screenshots/tela_vitoria.png" alt="Tela de Vitória com pontuação e Rank S" width="100%" />
      <br />
      <sub><b>Tela de Vitória & Ranks</b> — cálculo detalhado de pontuação, classificação (S/A/B/C) e salvamento de recorde</sub>
    </td>
  </tr>
</table>

---

## As 4 Fases Matemáticas

| Fase | Função | Equação | Desafio | Tempo Limite |
| :--- | :--- | :--- | :--- | :---: |
| **Fase 1** | Função Constante | `f(x) = c` | Conectar duas plataformas na mesma altura com uma reta horizontal | `60 s` |
| **Fase 2** | Função Afim | `f(x) = a·x + b` | Projetar uma rampa inclinada até o patamar direito elevado | `75 s` |
| **Fase 3** | Função Quadrática | `f(x) = a·x² + b·x + c` | Construir uma parábola que passe por baixo do bloco elétrico sem tocar no ácido | `90 s` |
| **Fase 4** | Função Senoidal | `f(x) = A·sin(B·x)` | Descer sob o bloco elétrico no teto e subir sobre os espinhos com uma onda | `90 s` |

---

## Controles e Recursos

### Controles
| Ação | Teclado / Mouse |
| :--- | :--- |
| Mover o robô | `A` / `D` ou `←` / `→` |
| Pular | `ESPAÇO`, `W` ou `↑` |
| Abrir estação de desenho (perto do lápis) | `E` ou clique no lápis |
| Escolher / ajustar coeficientes na modal | `↑` / `↓` (ou `TAB`), `←` / `→` ou botões `[-]` `[+]` |
| Solidificar rampa / cancelar modal | `ENTER` (Confirmar) / `ESC` (Cancelar) |
| Reiniciar sala | `R` |
| Ligar / desligar som e música | `M` |
| Pausar jogo | `ESC` ou `P` |

### Principais Funcionalidades Implementadas
- **Física e Colisão Analítica:** movimentação a 60 FPS com `delta_time`, gravidade, verificação de inclinação máxima na curva, colisão AABB com obstáculos e animação do robô por spritesheet (`robo.png`).
- **Pontuação e Ranks (`S`, `A`, `B`, `C`):** cálculo automático pela fórmula `(Tempo Restante × 100) + Bônus de Tentativas - Penalidades`, exibido na tela de vitória de cada fase.
- **Persistência em Disco (`hiscores.dat`):** gravação e leitura binária com `fopen`, `fwrite` e `fread`, exibindo recordes no Menu Principal, Seleção de Fases e Tela Final.
- **Áudio e Efeitos Sonoros (SFX):** música ambiente em loop via `ALLEGRO_AUDIO_STREAM` e efeitos `.wav` leves para pulo, bipe da modal, confirmação de rampa, vitória e Game Over.
- **Gerenciamento de Memória (< 100 MB):** destruição completa de bitmaps, fontes, samples, stream de áudio e add-ons (`al_destroy_*` / `al_shutdown_*`), sem vazamentos durante o loop de jogo.

---

## Arquitetura do Projeto

```text
function-runner/
├── FunctionRunner/
│   ├── main.c                  # Inicialização do Allegro 5, game loop 60 FPS e encerramento limpo
│   ├── configuracao.h          # Constantes globais, física, plano cartesiano e enums de estado
│   ├── jogo.h / jogo.c         # Coordenação geral, recursos, eventos e transições da máquina de estados
│   ├── fase.h / fase.c         # Lógica do cenário, piso analítico e colisão com obstáculos
│   ├── fases_dados.c           # Tabela de dados das 4 fases (Constante, Afim, Quadrática e Senoidal)
│   ├── rampa.h / rampa.c       # Avaliação de f(x), conversão unidade ↔ pixel, grade e curvas
│   ├── jogador.h / jogador.c   # Física do robô, limite de inclinação e animação por spritesheet
│   ├── lapis.h / lapis.c       # Estação de desenho e checagem de proximidade/clique
│   ├── porta.h / porta.c       # Porta EXIT de saída e condição de vitória
│   ├── modal.h / modal.c       # Janela modal de edição dos coeficientes (teclado e mouse)
│   ├── telas.h / telas.c       # HUD e todas as telas (Menu, Seleção, Pausa, Vitória, Game Over, Fim)
│   ├── pontuacao.h / .c        # Fórmula de pontuação e classificação em Ranks S, A, B e C
│   ├── recordes.h / .c         # Persistência binária de Hi-Score em hiscores.dat
│   ├── audio.h / audio.c       # Música em loop e efeitos sonoros com Allegro Audio/Acodec
│   ├── assets/                 # Sprites PNG, fontes JetBrainsMono TTF e áudios WAV leves
│   └── FunctionRunner.sln      # Solution e projeto Visual Studio (Allegro 5.2.11.3 via NuGet)
├── installer/
│   ├── InstaladorFunctionRunner.wxs # Manifesto WiX 5 para gerar o instalador único (.msi x64)
│   ├── licenca.rtf                  # Termos exibidos no assistente de instalação
│   └── FunctionRunner.iss           # Script alternativo Inno Setup
├── release/
│   └── InstaladorFunctionRunner.msi # Instalador Windows único (.msi x64 + DLLs + ícone + assets)
└── docs/
    └── screenshots/            # Capturas visuais utilizadas neste README
```

---

## Como Compilar a partir do Código-Fonte

### Pré-requisitos
- **Windows (x64)**
- **Visual Studio** com workload *Desenvolvimento para desktop com C++*
- **Inno Setup 6** *(opcional — apenas para regerar o instalador)*

### Compilando o Jogo
1. Clone o repositório:
   ```bash
   git clone https://github.com/felipefjesus/function-runner.git
   ```
2. Abra `FunctionRunner/FunctionRunner.sln` no Visual Studio.
3. Restaure os pacotes NuGet (`Allegro 5.2.11.3` e `AllegroDeps 1.16.0`).
4. Selecione a configuração **Release | x64** (ou **Debug | x64**) e compile (`Ctrl + Shift + B`).
   - Os arquivos da pasta `assets/` e as DLLs do Allegro são copiados automaticamente para o diretório de saída.

### Regerando o Instalador Windows (`.msi`)
Com o projeto compilado em `Release | x64` e o [WiX Toolset v5](https://wixtoolset.org/) instalado:
```bash
cd installer
wix build InstaladorFunctionRunner.wxs -ext WixToolset.UI.wixext -arch x64 -culture pt-BR -o Output\InstaladorFunctionRunner.msi
```

---

## Equipe — EFM SOFTWARE DEVELOPMENT

Projeto Integrador II — Ciência da Computação (2º Semestre):

- **Felipe Fragoso**
- **Enzo Bradaschia**
- **Miguel Herrero**

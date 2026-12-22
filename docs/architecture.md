---
title: Robô de Natal — Arquitetura de Sistema
version: 0.1.0
status: arquitetura em validação
---

# Robô de Natal — Arquitetura de Sistema

**Documento:** `architecture.mmd`  
**Versão:** 0.1.0  
**Status:** arquitetura proposta; integração física e firmware em validação  
**Disciplina:** Mecatrônica, Sistemas Embarcados, Visão Computacional e Software

## 1. Objetivo e escopo

Este documento descreve a arquitetura lógica e física do protótipo de um robô interativo natalino. O sistema está sendo desenvolvido de forma incremental, separando aquisição de imagem, controle das expressões dos olhos e controle da boca.

O objetivo funcional de longo prazo é detectar a presença de uma pessoa, orientar a expressão do robô, movimentar os olhos e reproduzir uma saudação por áudio.

**Distinção funcional importante:**
- **Detecção facial:** identifica a presença e a localização aproximada de um rosto em uma imagem.
- **Reconhecimento de identidade:** determina se o rosto pertence a uma pessoa previamente cadastrada. É uma funcionalidade diferente, mais exigente e ainda fora do escopo implementado.

## 2. Inventário de hardware e responsabilidades

| Subsistema | Hardware | Responsabilidade |
|---|---|---|
| Visão | ESP32-CAM AI-Thinker + OV2640 | Captura de imagem; processamento e detecção facial planejados |
| Olhos | ESP32-WROOM-32U + OLED SSD1306 128×64 | Renderização das expressões e animações dos olhos |
| Boca | ESP32 DevKit + OLED SSD1306 128×64 | Renderização das expressões e animação visual da fala |
| Áudio | Caixa Bluetooth existente | Reprodução de voz em etapa futura; compatibilidade e transmissão a validar |
| Interconexão | UART entre câmera e WROOM | Transporte de eventos de visão |

A arquitetura utiliza controladores separados para reduzir o acoplamento entre visão e animação facial. Cada subsistema pode ser desenvolvido e validado isoladamente.

## 3. Diagrama de contexto

```mermaid
flowchart TB
    HUMAN(["Pessoa / ambiente"])
    ROBOT["Robô de Natal"]
    HUMAN <-->|"Interação visual e sonora"| ROBOT

    subgraph ROBOT["Robô de Natal"]
        VISION["Visão computacional<br/>ESP32-CAM + OV2640"]
        EYES["Expressões dos olhos<br/>ESP32-WROOM-32U + OLED"]
        MOUTH["Expressões da boca<br/>ESP32 DevKit + OLED"]
        AUDIO["Saída de áudio<br/>Bluetooth — futuro"]
    end

    VISION -->|"Eventos de visão"| EYES
    EYES -.->|"Evento de interação — integração futura"| MOUTH
    EYES -.->|"Comandos de áudio — futuro"| AUDIO
```

## 4. Arquitetura funcional

```mermaid
flowchart TB
    START([Inicialização])
    INIT_CAM["Inicializar câmera OV2640"]
    INIT_EYES["Inicializar OLED dos olhos"]
    INIT_MOUTH["Inicializar OLED da boca"]
    CAPTURE["Capturar frame"]
    VALIDATE{"Frame válido?"}
    DETECT["Executar detecção facial"]
    FACE{"Rosto detectado?"}
    EVENT["Gerar evento e posição do rosto"]
    SEND["Transmitir evento por UART"]
    RECEIVE["WROOM recebe e valida mensagem"]
    UPDATE["Atualizar estado da expressão"]
    RENDER["Renderizar olhos no OLED"]
    IDLE["Manter expressão neutra / aguardar"]
    FUTURE["Integração de boca e áudio<br/>etapa futura"]

    START --> INIT_CAM --> INIT_EYES --> INIT_MOUTH --> CAPTURE
    CAPTURE --> VALIDATE
    VALIDATE -- Não --> CAPTURE
    VALIDATE -- Sim --> DETECT --> FACE
    FACE -- Sim --> EVENT --> SEND --> RECEIVE --> UPDATE --> RENDER
    FACE -- Não --> IDLE --> CAPTURE
    RENDER --> CAPTURE
    UPDATE -.-> FUTURE
```

## 5. Arquitetura de hardware e interfaces

### 5.1 Interconexão UART: ESP32-CAM → ESP32-WROOM-32U

```mermaid
flowchart LR
    subgraph CAM["ESP32-CAM AI-Thinker"]
        TX["GPIO 14<br/>TX UART"]
        GND_CAM["GND"]
    end

    subgraph WROOM["ESP32-WROOM-32U"]
        RX["GPIO 16<br/>RX2 UART"]
        GND_WROOM["GND"]
    end

    TX -->|"UART assíncrona<br/>nível lógico 3,3 V"| RX
    GND_CAM --- GND_WROOM
```

**Mapeamento proposto:**

| Origem | Destino | Sinal |
|---|---|---|
| ESP32-CAM GPIO 14 | WROOM GPIO 16 (RX2) | TX → RX |
| ESP32-CAM GND | WROOM GND | Referência comum |

**Restrições e cuidados:**
1. A ligação é cruzada: TX da câmera ao RX da WROOM.
2. Não conectar TX com TX.
3. Os GPIOs ESP32 operam em lógica de 3,3 V; não aplicar 5 V aos pinos de sinal.
4. Na AI-Thinker, GPIO 14 também é associado ao barramento do microSD. Não utilizar microSD simultaneamente com esta atribuição sem revisar o pinout.
5. A UART deve ser configurada nos dois firmwares com baud rate, quantidade de bits, paridade e stop bits idênticos.
6. A comunicação física ainda deve ser validada com um teste de loop de mensagens antes da integração da visão.

### 5.2 Display OLED dos olhos — WROOM

```mermaid
flowchart LR
    subgraph MCU["ESP32-WROOM-32U"]
        VCC["3V3"]
        GND["GND"]
        SDA["GPIO 27 / SDA"]
        SCL["GPIO 32 / SCL"]
    end

    subgraph DISPLAY["OLED SSD1306 128×64"]
        DVCC["VCC"]
        DGND["GND"]
        DSDA["SDA"]
        DSCL["SCL"]
    end

    VCC --> DVCC
    GND --> DGND
    SDA --> DSDA
    SCL --> DSCL
```

Configuração de firmware:

```cpp
#define OLED_SDA 27
#define OLED_SCL 32
#define OLED_ADDRESS 0x3C
```

### 5.3 Display OLED da boca — DevKit

```mermaid
flowchart LR
    subgraph MCU["ESP32 DevKit"]
        VCC["3V3"]
        GND["GND"]
        SDA["GPIO 22 / SDA"]
        SCL["GPIO 19 / SCL"]
    end

    subgraph DISPLAY["OLED SSD1306 128×64"]
        DVCC["VCC"]
        DGND["GND"]
        DSDA["SDA"]
        DSCL["SCL"]
    end

    VCC --> DVCC
    GND --> DGND
    SDA --> DSDA
    SCL --> DSCL
```

Configuração de firmware:

```cpp
#define OLED_SDA 22
#define OLED_SCL 19
#define OLED_ADDRESS 0x3C
```

Os displays estão em controladores e barramentos I²C independentes; portanto, podem utilizar o mesmo endereço I²C sem conflito entre si.

## 6. Topologia de alimentação

```mermaid
flowchart TB
    PSU["Fontes reguladas e independentes<br/>dimensionadas por carga"]

    PSU --> CAM_PWR["5 V regulados<br/>ESP32-CAM"]
    PSU --> WROOM_PWR["USB / 5 V de entrada<br/>ESP32-WROOM-32U"]
    PSU --> DEVKIT_PWR["USB / 5 V de entrada<br/>ESP32 DevKit"]

    CAM_PWR --> CAM["ESP32-CAM + OV2640"]
    WROOM_PWR --> WROOM["WROOM + OLED olhos"]
    DEVKIT_PWR --> DEVKIT["DevKit + OLED boca"]

    CAM -.->|"Referência GND comum<br/>para UART"| WROOM
```

**Requisitos elétricos:**
- A ESP32-CAM deve receber alimentação regulada e estável, adequada aos picos de consumo de câmera e rádio.
- Na bancada, manter as placas alimentadas por suas entradas apropriadas. Não interligar saídas de 5 V de fontes USB diferentes.
- Para sinais UART entre placas alimentadas separadamente, conectar os GNDs.
- Verificar a tensão de alimentação admitida pelo módulo OLED específico.
- Motores, servos e amplificadores de áudio devem possuir estágio de alimentação/acionamento próprio; não alimentar cargas de potência diretamente pelos GPIOs.
- Antes de ligar, conferir polaridade, continuidade e ausência de curto entre alimentação e GND.

## 7. Protocolo de comunicação entre visão e olhos

A primeira versão do protocolo será textual, terminada em newline (`\n`), para facilitar diagnóstico no Serial Monitor.

```mermaid
sequenceDiagram
    participant CAM as ESP32-CAM
    participant UART as UART
    participant W as ESP32-WROOM
    participant OLED as OLED dos olhos

    CAM->>CAM: Capturar frame
    CAM->>CAM: Processar / detectar rosto
    alt Rosto detectado
        CAM->>UART: ROSTO_DETECTADO\n
        UART->>W: Entregar mensagem
        W->>W: Validar e atualizar estado
        W->>OLED: Renderizar expressão FELIZ
    else Rosto ausente
        CAM->>UART: ROSTO_AUSENTE\n
        UART->>W: Entregar mensagem
        W->>W: Aplicar timeout / estado neutro
        W->>OLED: Renderizar expressão NORMAL
    end
```

Mensagens iniciais propostas:

| Mensagem | Semântica | Comportamento esperado |
|---|---|---|
| `ROSTO_DETECTADO` | Um rosto foi detectado | Expressão feliz ou curiosa |
| `ROSTO_AUSENTE` | Nenhum rosto permaneceu detectado durante o intervalo definido | Retornar ao estado neutro |
| `POSICAO:x,y` | Coordenadas do centro do rosto | Futuro controle de direção do olhar |

O protocolo ainda é uma proposta. Antes de estabilizá-lo, definir framing, validação, timeout, frequência máxima de eventos e tratamento de mensagens inválidas.

## 8. Máquina de estados de interação

```mermaid
stateDiagram-v2
    [*] --> Inicializando
    Inicializando --> AguardandoCamera: câmera pronta
    AguardandoCamera --> SemRosto: frame válido sem rosto
    AguardandoCamera --> RostoDetectado: rosto localizado
    SemRosto --> RostoDetectado: rosto localizado
    RostoDetectado --> Interagindo: evento recebido pela WROOM
    Interagindo --> Acompanhando: posição disponível
    Acompanhando --> Interagindo: rosto continua presente
    Interagindo --> SemRosto: timeout sem detecção
    Acompanhando --> SemRosto: timeout sem detecção
    SemRosto --> AguardandoCamera: próximo ciclo
```

## 9. Mapa consolidado de GPIOs

| Placa | GPIO | Função | Condição |
|---|---:|---|---|
| ESP32-CAM AI-Thinker | 14 | TX UART proposto | Compartilhado com função de microSD |
| ESP32-CAM AI-Thinker | 0, 5, 18, 19, 21, 22, 23, 25, 26, 27, 32, 34, 35, 36, 39 | Interface da OV2640 conforme pinout | Reservados à câmera |
| ESP32-WROOM-32U | 16 | RX2 UART | Recebe eventos da câmera |
| ESP32-WROOM-32U | 27 | SDA OLED olhos | I²C |
| ESP32-WROOM-32U | 32 | SCL OLED olhos | I²C |
| ESP32 DevKit | 22 | SDA OLED boca | I²C |
| ESP32 DevKit | 19 | SCL OLED boca | I²C |

> O mapa pressupõe ESP32-CAM AI-Thinker com OV2640. Confirmar a revisão exata da placa antes da montagem. Não utilizar GPIOs da câmera para periféricos adicionais.

## 10. Estratégia de firmware e software

```mermaid
flowchart TB
    subgraph CAM_FW["Firmware da ESP32-CAM"]
        C1["Camera HAL / inicialização OV2640"]
        C2["Aquisição de frames"]
        C3["Pipeline de visão"]
        C4["Detecção facial"]
        C5["Publicador de eventos UART"]
        C1 --> C2 --> C3 --> C4 --> C5
    end

    subgraph W_FW["Firmware da WROOM"]
        W1["Driver UART"]
        W2["Parser e validação"]
        W3["Gerenciador de estado"]
        W4["Motor de expressões"]
        W5["Driver OLED"]
        W1 --> W2 --> W3 --> W4 --> W5
    end

    C5 --> W1
```

**Diretrizes de implementação:**
- Separar drivers, lógica de aplicação e protocolo.
- Evitar delays longos no loop principal; usar `millis()` ou tarefas/temporizadores quando apropriado.
- Definir limites de frequência para captura, processamento e envio de eventos.
- Validar mensagens antes de alterar estado.
- Registrar inicialização, erros e eventos no Serial Monitor a 115200 baud.
- Definir comportamento degradado quando a câmera ou a comunicação UART falhar.
- Fixar versões de bibliotecas e do Arduino-ESP32 Core no registro do projeto.

## 11. Plano de integração e critérios de aceite

```mermaid
flowchart TD
    T1["Teste 1: OLED dos olhos isolado"]
    T2["Teste 2: OLED da boca isolado"]
    T3["Teste 3: inicialização OV2640"]
    T4["Teste 4: captura repetida de frames"]
    T5["Teste 5: UART com mensagem fixa"]
    T6["Teste 6: detecção facial"]
    T7["Teste 7: evento de rosto altera expressão"]
    T8["Teste 8: ausência de rosto retorna ao neutro"]
    T9["Teste 9: integração de boca e áudio"]

    T1 --> T2 --> T3 --> T4 --> T5 --> T6 --> T7 --> T8 --> T9
```

| ID | Validação | Critério de aceite | Estado |
|---|---|---|---|
| HW-01 | OLED olhos | Inicializa e desenha todas as expressões previstas | Em teste |
| HW-02 | OLED boca | Inicializa e desenha todas as expressões previstas | Em teste |
| CAM-01 | OV2640 | Inicialização sem erro | Pendente |
| CAM-02 | Captura | Frames válidos em sequência | Pendente |
| UART-01 | UART | Mensagem de teste recebida sem corrupção | Pendente |
| CV-01 | Visão | Rosto presente detectado em cenário de teste | Pendente |
| INT-01 | Integração | Evento de rosto altera a expressão dos olhos | Pendente |
| INT-02 | Timeout | Ausência de rosto retorna o robô ao estado neutro | Pendente |
| AUD-01 | Áudio | Reprodução de saudação audível e estável | Futuro |

## 12. Riscos técnicos e mitigação

| Risco | Impacto | Mitigação |
|---|---|---|
| Alimentação insuficiente da ESP32-CAM | Reset, falha de captura ou instabilidade | Fonte regulada dimensionada e teste sob carga |
| Conflito de GPIO 14 com microSD | UART indisponível ou conflito de barramento | Não utilizar microSD nessa configuração ou revisar pinos |
| Modelo/pinout incorreto da câmera | Falha de inicialização | Confirmar AI-Thinker e OV2640 fisicamente |
| Diferença de configuração UART | Dados ilegíveis | Mesmos parâmetros seriais e teste isolado |
| Core Arduino incompatível com exemplo de visão | Falha de compilação | Selecionar implementação compatível e fixar versão |
| Falsos positivos na detecção | Expressões acionadas indevidamente | Limiar, persistência temporal e timeout |
| Perda de comunicação | Estado facial inconsistente | Timeout e estado seguro/neutro |

## 13. Roadmap

```mermaid
flowchart LR
    A["Bancada e OLEDs"] --> B["Câmera e captura"]
    B --> C["UART entre placas"]
    C --> D["Detecção facial"]
    D --> E["Expressões reativas"]
    E --> F["Rastreamento do olhar"]
    F --> G["Áudio e sincronização"]
    G --> H["Integração mecânica e acabamento"]
```

## 14. Premissas, decisões em aberto e limites

- O hardware descrito corresponde às placas identificadas até agora; confirmar modelos e revisões antes da montagem definitiva.
- A detecção facial ainda não foi validada no hardware.
- Reconhecimento de identidade não está implementado.
- A posição do rosto ainda não está sendo convertida em comando de movimento dos olhos.
- A comunicação entre WROOM e DevKit para sincronizar boca e olhos ainda precisa ser definida.
- A transmissão de áudio Bluetooth depende de validar o perfil suportado pela placa, biblioteca e caixa de som.
- A alimentação final do robô deverá ser dimensionada considerando todas as placas, câmera, áudio e eventuais atuadores.

## 15. Princípios de engenharia do projeto

1. **Modularidade:** cada placa tem responsabilidade clara.
2. **Interfaces explícitas:** sinais, GPIOs e mensagens são documentados.
3. **Validação incremental:** testar cada subsistema antes da integração.
4. **Observabilidade:** logs seriais para diagnóstico e rastreabilidade.
5. **Segurança elétrica:** alimentação e níveis lógicos revisados antes de energizar.
6. **Evolução controlada:** decisões e mudanças de hardware devem atualizar este documento.

---

**Robô de Natal —** um projeto de experimentação em mecatrônica, sistemas embarcados e inteligência artificial, construído, testado e documentado etapa por etapa.

# Robô de Natal --- Ligações, arquitetura e integração

> Documento de engenharia do protótipo. Registra a arquitetura física e
> lógica, as interfaces entre placas e os cuidados necessários para
> evoluir o robô com segurança.

**Status:** arquitetura inicial / montagem em validação\
**Plataforma:** ESP32 + ESP32-CAM + displays OLED SSD1306\
**Objetivo:** construir um robô natalino capaz de detectar a presença de
um rosto, expressar emoções e, em etapas futuras, responder por voz.

------------------------------------------------------------------------

## 1. Visão geral do sistema

O protótipo está dividido em três unidades de processamento:

  -----------------------------------------------------------------------
  Unidade                 Responsabilidade        Periféricos
  ----------------------- ----------------------- -----------------------
  ESP32-CAM AI-Thinker +  Captura de imagens e    Câmera OV2640
  OV2640                  futura detecção facial  

  ESP32-WROOM-32U ---     Controle das expressões OLED SSD1306 128×64
  olhos                   e animações dos olhos   

  ESP32 DevKit --- boca   Controle das expressões OLED SSD1306 128×64
                          e animações da boca     
  -----------------------------------------------------------------------

A divisão mantém captura de imagem separada da renderização das
expressões. Isso facilita testar cada subsistema isoladamente e reduz o
acoplamento entre firmware.

> **Escopo atual:** a câmera está sendo preparada para captura de
> imagens. A detecção facial e o protocolo de eventos entre placas ainda
> precisam ser implementados e validados. A animação da boca e dos olhos
> já possui código de teste independente.

------------------------------------------------------------------------

## 2. Arquitetura física

### 2.1 Diagrama de blocos

``` mermaid
flowchart TB
    CAM["ESP32-CAM AI-Thinker<br/>OV2640"]
    EYES["ESP32-WROOM-32U<br/>Firmware dos olhos"]
    MOUTH["ESP32 DevKit<br/>Firmware da boca"]
    OLED_E["OLED SSD1306<br/>Olhos · 128×64"]
    OLED_M["OLED SSD1306<br/>Boca · 128×64"]
    AUDIO["Áudio Bluetooth<br/>Etapa futura"]

    CAM -->|"UART TX → RX<br/>evento de visão"| EYES
    EYES --> OLED_E
    MOUTH --> OLED_M
    EYES -.->|"futura integração"| AUDIO
```

### 2.2 Comunicação entre ESP32-CAM e ESP32-WROOM-32U

A comunicação inicial será UART unidirecional: a ESP32-CAM transmite e a
WROOM recebe.

  Origem --- ESP32-CAM                   Destino --- ESP32-WROOM-32U   Função
  -------------------------------------- ----------------------------- ---------------------------
  GPIO 14 (TX configurado no firmware)   GPIO 16 (RX2)                 Dados seriais
  GND                                    GND                           Referência elétrica comum

**Observações importantes:**

-   GPIO 14 na AI-Thinker também é associado ao sinal de clock do cartão
    microSD. Nesta montagem, não utilizar o cartão microSD enquanto esse
    pino estiver dedicado à UART.
-   A UART precisa ser inicializada explicitamente no firmware dos dois
    lados com a mesma velocidade e parâmetros seriais.
-   O fio de dados é cruzado: TX da câmera vai ao RX da WROOM.
-   Não conectar TX com TX.
-   Os níveis lógicos UART das placas ESP32 são de 3,3 V. Não aplicar
    sinal de 5 V aos GPIOs.
-   A conexão física não significa que a detecção facial já esteja
    implementada; o evento só será transmitido depois que o firmware de
    visão estiver pronto.

### 2.3 Diagrama UART

``` mermaid
flowchart LR
    subgraph C["ESP32-CAM AI-Thinker"]
      TX["GPIO 14<br/>TX"]
      G1["GND"]
    end

    subgraph W["ESP32-WROOM-32U"]
      RX["GPIO 16<br/>RX2"]
      G2["GND"]
    end

    TX -->|"UART · 3,3 V"| RX
    G1 --- G2
```

------------------------------------------------------------------------

## 3. Ligações dos displays OLED

Cada display possui seu próprio controlador I²C. Os endereços podem ser
iguais (`0x3C`) porque estão conectados a placas diferentes e
barramentos separados.

### 3.1 OLED dos olhos --- ESP32-WROOM-32U

  OLED SSD1306   ESP32-WROOM-32U   Cor sugerida
  -------------- ----------------- --------------
  VCC            3V3               Vermelho
  GND            GND               Preto
  SDA            GPIO 27           Amarelo
  SCL            GPIO 32           Verde

``` mermaid
flowchart LR
    subgraph W["ESP32-WROOM-32U · Olhos"]
      V3["3V3"]
      WG["GND"]
      SDA["GPIO 27"]
      SCL["GPIO 32"]
    end

    subgraph O["OLED SSD1306 · Olhos"]
      OV["VCC"]
      OG["GND"]
      OSDA["SDA"]
      OSCL["SCL"]
    end

    V3 --> OV
    WG --> OG
    SDA --> OSDA
    SCL --> OSCL
```

Configuração de firmware:

``` cpp
#define OLED_SDA 27
#define OLED_SCL 32
#define OLED_ADDRESS 0x3C
```

### 3.2 OLED da boca --- ESP32 DevKit

  OLED SSD1306   ESP32 DevKit   Cor sugerida
  -------------- -------------- --------------
  VCC            3V3            Vermelho
  GND            GND            Preto
  SDA            GPIO 22        Amarelo
  SCL            GPIO 19        Verde

``` mermaid
flowchart LR
    subgraph D["ESP32 DevKit · Boca"]
      V3["3V3"]
      DG["GND"]
      SDA["GPIO 22"]
      SCL["GPIO 19"]
    end

    subgraph O["OLED SSD1306 · Boca"]
      OV["VCC"]
      OG["GND"]
      OSDA["SDA"]
      OSCL["SCL"]
    end

    V3 --> OV
    DG --> OG
    SDA --> OSDA
    SCL --> OSCL
```

Configuração de firmware:

``` cpp
#define OLED_SDA 22
#define OLED_SCL 19
#define OLED_ADDRESS 0x3C
```

------------------------------------------------------------------------

## 4. Alimentação e integridade elétrica

A alimentação deve ser dimensionada para as placas e periféricos reais
utilizados.

-   Alimentar a ESP32-CAM pelo pino 5V com uma fonte regulada e estável,
    dimensionada para os picos de consumo da câmera e do Wi-Fi. Como
    referência inicial, considerar fonte de 5 V com capacidade de pelo
    menos 1 A para a placa, validando o consumo real.
-   A ESP32-WROOM-32U e a ESP32 DevKit podem permanecer alimentadas por
    USB durante a fase de bancada.
-   Quando houver comunicação por UART entre placas alimentadas por
    fontes diferentes, unir os GNDs.
-   Não conectar a saída de 5 V de uma placa ao pino 3V3 de outra.
-   Não alimentar motores, servos ou alto-falantes diretamente pelos
    GPIOs.
-   Antes de energizar, verificar polaridade, tensão do módulo OLED e
    continuidade dos fios.

**Importante:** não interligar os pinos 5V das fontes USB entre si. Para
uma versão portátil, será necessário projetar uma distribuição de
energia própria, com reguladores e capacidade de corrente adequados.

------------------------------------------------------------------------

## 5. Arquitetura lógica e fluxo de eventos

A intenção é manter os módulos independentes e trocar mensagens pequenas
e explícitas.

``` mermaid
sequenceDiagram
    participant Camera as ESP32-CAM
    participant Eyes as ESP32-WROOM-32U
    participant OLED as OLED dos olhos
    participant Mouth as ESP32 DevKit
    participant OLEDM as OLED da boca

    Camera->>Camera: Captura imagem
    Camera->>Camera: Detecta rosto (etapa futura)
    Camera->>Eyes: UART: ROSTO_DETECTADO
    Eyes->>OLED: Atualiza expressão para FELIZ
    Eyes->>Mouth: Evento de interação (futura integração)
    Mouth->>OLEDM: Anima sorriso / fala
```

### 5.1 Protocolo de mensagens proposto

Para a primeira integração, utilizar mensagens textuais terminadas em
newline (`\n`), fáceis de inspecionar no Monitor Serial.

  -----------------------------------------------------------------------
  Mensagem proposta       Significado             Ação esperada
  ----------------------- ----------------------- -----------------------
  `ROSTO_DETECTADO`       Um rosto foi localizado Olhos passam para
                          no quadro               expressão feliz

  `ROSTO_AUSENTE`         Nenhum rosto foi        Retornar à expressão
                          localizado por um       neutra
                          intervalo definido      

  `POSICAO:x,y`           Centro do rosto         Futuro acompanhamento
                          normalizado ou          do olhar
                          convertido para         
                          coordenadas             
  -----------------------------------------------------------------------

O protocolo é uma proposta de integração. Os nomes, formato e tratamento
de repetição devem ser consolidados no firmware antes de serem
considerados contrato estável.

------------------------------------------------------------------------

## 6. Responsabilidades de firmware

``` mermaid
flowchart TB
    subgraph F1["Firmware · ESP32-CAM"]
      A["Inicializar sensor OV2640"]
      B["Capturar frame"]
      C["Processar imagem"]
      D["Detectar rosto"]
      E["Enviar evento UART"]
      A --> B --> C --> D --> E
    end

    subgraph F2["Firmware · WROOM"]
      F["Inicializar UART"]
      G["Receber e validar mensagem"]
      H["Atualizar estado da expressão"]
      I["Renderizar OLED dos olhos"]
      F --> G --> H --> I
    end

    E --> F
```

### Princípios de implementação

-   Separar inicialização de hardware, lógica de visão, protocolo e
    renderização.
-   Não bloquear o loop principal com delays longos durante a
    integração.
-   Usar `millis()` ou temporizadores para animações periódicas.
-   Validar mensagens recebidas antes de alterar o estado do robô.
-   Registrar eventos e falhas no Serial Monitor a 115200 baud.
-   Testar cada placa isoladamente antes do teste integrado.

------------------------------------------------------------------------

## 7. Mapa de pinos consolidado

  --------------------------------------------------------------------------
  Placa                              GPIO Uso              Observação
  ----------------- --------------------- ---------------- -----------------
  ESP32-CAM                            14 TX UART proposto Não usar microSD
                                                           simultaneamente

  ESP32-CAM           32, 26, 27, 35, 34, Interface da     Pinos dedicados à
                      39, 36, 21, 19, 18, OV2640           câmera conforme
                         5, 25, 23, 22, 0                  pinout AI-Thinker

  ESP32-WROOM-32U                      16 RX2 UART         Recebe dados da
                                                           câmera

  ESP32-WROOM-32U                      27 SDA OLED dos     I²C
                                          olhos            

  ESP32-WROOM-32U                      32 SCL OLED dos     I²C
                                          olhos            

  ESP32 DevKit                         22 SDA OLED da boca I²C

  ESP32 DevKit                         19 SCL OLED da boca I²C
  --------------------------------------------------------------------------

> O mapa da câmera pressupõe a placa AI-Thinker ESP32-CAM com OV2640.
> Confirme a serigrafia e o modelo físico antes de usar o pinout. Não
> reutilize GPIOs ocupados pela câmera.

------------------------------------------------------------------------

## 8. Plano de validação

  -----------------------------------------------------------------------
  ID                Teste             Critério de       Status
                                      aceite            
  ----------------- ----------------- ----------------- -----------------
  HW-01             OLED dos olhos    Display           Em teste
                                      inicializa e      
                                      desenha           
                                      expressões        

  HW-02             OLED da boca      Display           Em teste
                                      inicializa e      
                                      desenha           
                                      expressões        

  CAM-01            Inicialização     Sensor inicializa Pendente
                    OV2640            sem erro          

  CAM-02            Captura de imagem Frames são        Pendente
                                      capturados        
                                      repetidamente     

  UART-01           Comunicação entre WROOM recebe      Pendente
                    placas            mensagem de teste 
                                      da CAM            

  CV-01             Detecção facial   Um rosto presente Pendente
                                      é detectado       

  INT-01            Evento de rosto   Evento recebido   Pendente
                                      altera a          
                                      expressão dos     
                                      olhos             

  INT-02            Ausência de rosto Robô retorna ao   Pendente
                                      estado neutro     
                                      após timeout      
  -----------------------------------------------------------------------

------------------------------------------------------------------------

## 9. Próximas evoluções

1.  Validar a captura de imagem na ESP32-CAM.
2.  Escolher e validar a implementação de detecção facial compatível com
    a versão instalada do ESP32 Arduino Core.
3.  Implementar e testar UART com uma mensagem fixa antes de integrar
    visão computacional.
4.  Enviar eventos de detecção facial para a WROOM.
5.  Evoluir de detecção para localização do rosto e acompanhamento do
    olhar.
6.  Integrar a animação da boca e dos olhos.
7.  Adicionar áudio Bluetooth ou outro caminho de reprodução de voz.
8.  Projetar alimentação e montagem física definitivas.

------------------------------------------------------------------------

## 10. Registro de decisões e limitações

-   A arquitetura usa três placas para manter visão, olhos e boca
    desacoplados.
-   A comunicação inicial entre câmera e WROOM é UART unidirecional.
-   Os displays OLED usam barramentos I²C independentes.
-   A detecção facial ainda não está concluída.
-   Detecção facial identifica a presença/localização de um rosto;
    reconhecimento de identidade exige outra etapa e uma implementação
    específica.
-   A animação visual de fala não significa que exista áudio reproduzido
    ou sincronizado.

------------------------------------------------------------------------

## 11. Contribuição e aprendizado

Este projeto é um experimento de robótica feito por etapas. A
documentação registra as decisões de hardware e software para facilitar
a reprodução, a depuração e a colaboração.

A intenção é compartilhar o caminho completo --- inclusive os testes que
não funcionarem de primeira --- e aprender com a comunidade.

**Robô de Natal --- construindo, testando, aprendendo e
compartilhando.**

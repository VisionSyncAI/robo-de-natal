# 🎄 Robô de Natal --- Expressões faciais com ESP32 e OLED

> Um projeto de hobby, experimentação e aprendizado compartilhado com a
> comunidade.

Estou construindo um pequeno robô interativo para o Natal. A ideia é
desenvolver, passo a passo, um personagem capaz de enxergar, expressar
emoções, movimentar os olhos e a boca e, futuramente, interagir por voz.

O projeto é uma oportunidade de explorar eletrônica, programação
embarcada, comunicação entre microcontroladores e robótica aplicada.
Quero compartilhar não só o resultado, mas também o processo: testes,
ajustes, erros e aprendizados.

Neste primeiro estágio, o foco é a **boca do robô**, controlada por uma
ESP32 e um display OLED.

------------------------------------------------------------------------

## 🤖 Animação demonstrativa

A animação abaixo é uma referência visual do comportamento desejado para a boca do robô: alternar entre posições fechadas e abertas, com uma expressão sorridente entre os movimentos.

![Animação demonstrativa da boca do robô de Natal](boca-robo.gif)

> Esta animação é ilustrativa. O firmware atual desenha a boca no OLED e alterna os estados visualmente; a sincronização com áudio será desenvolvida em uma próxima etapa.

## 1. Objetivo desta etapa

Desenvolver expressões faciais simples em um display OLED SSD1306 de 128
× 64 pixels e permitir a seleção das expressões pelo Monitor Serial do
Arduino IDE.

As expressões são desenhadas por software. A animação de fala, nesta
versão, é apenas visual: a boca alterna entre aberta e fechada. A
reprodução de áudio será integrada em uma etapa futura.

## 2. Hardware utilizado

-   ESP32 DevKit
-   Display OLED SSD1306, 128 × 64 pixels
-   Protoboard
-   Cabos jumper

### Ligações do display

  OLED SSD1306   ESP32
  -------------- ---------
  VCC            3V3
  GND            GND
  SDA            GPIO 22
  SCL            GPIO 19

**Configuração I²C utilizada**

  Parâmetro      Valor
  -------------- ------------
  Endereço I²C   `0x3C`
  SDA            `GPIO 22`
  SCL            `GPIO 19`
  Resolução      `128 × 64`

> Confira as marcações do seu módulo OLED antes de energizar. Alguns
> módulos podem ter disposição de pinos diferente.

## 3. Bibliotecas

Instale pelo Library Manager do Arduino IDE:

-   **Adafruit GFX Library**
-   **Adafruit SSD1306**

A biblioteca `Wire` já faz parte do ambiente Arduino para ESP32.

## 4. Expressões implementadas

  Comando no Serial Monitor   Expressão   Descrição
  --------------------------- ----------- -----------------------------------------
  `1`                         Normal      Boca neutra
  `2`                         Feliz       Sorriso
  `3`                         Triste      Curva voltada para baixo
  `4`                         Surpresa    Boca aberta
  `5`                         Falando     Alternância entre boca aberta e fechada
  `6`                         Dormindo    Boca fechada com indicação `zZ`

## 5. Organização do código

O código separa o desenho de cada expressão em funções específicas:

-   `bocaNormal()` --- desenha a expressão neutra.
-   `bocaFeliz()` --- desenha um sorriso.
-   `bocaTriste()` --- desenha uma expressão triste.
-   `bocaSurpresa()` --- desenha a boca aberta.
-   `animarFala()` --- alterna entre os estados aberto e fechado.
-   `bocaDormindo()` --- desenha a expressão de descanso.
-   `mostrarExpressao()` --- seleciona e apresenta a expressão
    solicitada.

A enumeração `Expressao` representa os estados possíveis de forma
explícita, facilitando a manutenção e a inclusão de novas expressões.

### Controle de tempo

A animação de fala utiliza `millis()` para controlar os intervalos sem
depender de um `delay()` contínuo no laço principal. Isso deixa o código
mais preparado para evoluir e executar outras tarefas durante a
animação.

## 6. Como executar

1.  Monte as ligações conforme a tabela da seção 2.
2.  Abra o Arduino IDE.
3.  Instale as bibliotecas Adafruit GFX e Adafruit SSD1306.
4.  Selecione a placa ESP32 Dev Module (ou o modelo correspondente à sua
    DevKit).
5.  Selecione a porta COM correta.
6.  Carregue o sketch na placa.
7.  Abra o Monitor Serial e configure a velocidade para **115200 baud**.
8.  Envie um dos comandos de `1` a `6` para testar as expressões.

## 7. Monitor Serial

Ao iniciar, o programa informa que a boca foi inicializada e apresenta
os comandos disponíveis. O Monitor Serial também permite acompanhar os
testes durante o desenvolvimento.

## 8. Próximas etapas

O projeto está sendo desenvolvido de forma incremental, validando cada
parte antes de integrar o conjunto.

-   [x] Inicializar o display OLED.
-   [x] Desenhar expressões da boca.
-   [x] Selecionar expressões pelo Monitor Serial.
-   [x] Criar animação visual de fala.
-   [ ] Integrar a animação da boca com os olhos.
-   [ ] Integrar a ESP32-CAM para captura e detecção de rostos.
-   [ ] Estabelecer comunicação entre as placas ESP32.
-   [ ] Fazer os olhos acompanharem a posição do rosto.
-   [ ] Integrar reprodução de áudio por Bluetooth.
-   [ ] Sincronizar voz, boca e expressões faciais.

## 9. Escopo e observações

Esta etapa **não realiza reconhecimento de identidade** e ainda não
reproduz voz. O objetivo atual é validar o display e as expressões
visuais da boca. A detecção de rosto, a comunicação entre placas e o
áudio serão implementados e testados separadamente.

## 10. Compartilhando o processo

A ideia é construir um robô que seja mais do que um conjunto de
componentes: um pequeno personagem com o qual as pessoas possam
interagir.

Por enquanto, tudo começa com alguns pixels em uma tela OLED. Aos
poucos, esses pixels vão ganhando expressões e personalidade.

É um projeto de hobby, mas também uma oportunidade de aprender,
experimentar e compartilhar conhecimento com a comunidade.

------------------------------------------------------------------------

🎄 **Projeto em desenvolvimento --- Robô de Natal**

*Construindo, testando, errando, aprendendo e compartilhando.*

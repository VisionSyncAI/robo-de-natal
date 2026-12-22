
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_SDA 22
#define OLED_SCL 19
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 boca(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

enum Expressao {
  NORMAL,
  FELIZ,
  TRISTE,
  SURPRESA,
  FALANDO,
  DORMINDO
};

Expressao expressaoAtual = NORMAL;

unsigned long tempoAnterior = 0;
bool bocaAberta = false;

void limparTela() {
  boca.clearDisplay();
  boca.display();
}

void bocaNormal() {
  boca.clearDisplay();
  boca.drawRoundRect(42, 27, 44, 9, 4, SSD1306_WHITE);
  boca.display();
}

void bocaFeliz() {
  boca.clearDisplay();

  boca.drawLine(40, 35, 50, 43, SSD1306_WHITE);
  boca.drawLine(50, 43, 64, 47, SSD1306_WHITE);
  boca.drawLine(64, 47, 78, 43, SSD1306_WHITE);
  boca.drawLine(78, 43, 88, 35, SSD1306_WHITE);

  boca.display();
}

void bocaTriste() {
  boca.clearDisplay();

  boca.drawLine(40, 45, 50, 36, SSD1306_WHITE);
  boca.drawLine(50, 36, 64, 32, SSD1306_WHITE);
  boca.drawLine(64, 32, 78, 36, SSD1306_WHITE);
  boca.drawLine(78, 36, 88, 45, SSD1306_WHITE);

  boca.display();
}

void bocaSurpresa() {
  boca.clearDisplay();

  boca.fillRoundRect(
    51, 17, 26, 35, 12,
    SSD1306_WHITE
  );

  boca.display();
}

void bocaDormindo() {
  boca.clearDisplay();

  boca.drawLine(48, 36, 80, 36, SSD1306_WHITE);

  boca.setTextSize(1);
  boca.setTextColor(SSD1306_WHITE);
  boca.setCursor(87, 15);
  boca.print("zZ");

  boca.display();
}

void animarFala() {
  boca.clearDisplay();

  if (bocaAberta) {
    boca.fillRoundRect(
      43, 17, 42, 35, 12,
      SSD1306_WHITE
    );
  } else {
    boca.drawRoundRect(
      39, 27, 50, 12, 5,
      SSD1306_WHITE
    );
  }

  boca.display();
}

void mostrarExpressao(Expressao expressao) {
  expressaoAtual = expressao;

  switch (expressao) {
    case NORMAL:
      bocaNormal();
      break;

    case FELIZ:
      bocaFeliz();
      break;

    case TRISTE:
      bocaTriste();
      break;

    case SURPRESA:
      bocaSurpresa();
      break;

    case FALANDO:
      animarFala();
      break;

    case DORMINDO:
      bocaDormindo();
      break;
  }
}

void setup() {
  Serial.begin(115200);

  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(100000);

  if (!boca.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDRESS
  )) {
    Serial.println("Erro ao iniciar OLED!");
    while (true) {
      delay(1000);
    }
  }

  mostrarExpressao(NORMAL);

  Serial.println("Boca do robo iniciada!");
  Serial.println("Digite no Monitor Serial:");
  Serial.println("1 = Normal");
  Serial.println("2 = Feliz");
  Serial.println("3 = Triste");
  Serial.println("4 = Surpresa");
  Serial.println("5 = Falando");
  Serial.println("6 = Dormindo");
}

void loop() {

  // Controle pelo Monitor Serial
  if (Serial.available()) {
    char comando = Serial.read();

    switch (comando) {
      case '1':
        mostrarExpressao(NORMAL);
        break;

      case '2':
        mostrarExpressao(FELIZ);
        break;

      case '3':
        mostrarExpressao(TRISTE);
        break;

      case '4':
        mostrarExpressao(SURPRESA);
        break;

      case '5':
        mostrarExpressao(FALANDO);
        break;

      case '6':
        mostrarExpressao(DORMINDO);
        break;
    }
  }

  // Animação da boca enquanto fala
  if (expressaoAtual == FALANDO) {
    if (millis() - tempoAnterior >= 180) {
      tempoAnterior = millis();
      bocaAberta = !bocaAberta;
      animarFala();
    }
  }
}

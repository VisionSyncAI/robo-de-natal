
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

#define OLED_SDA 27
#define OLED_SCL 32
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

unsigned long ultimoBlink = 0;
unsigned long ultimaFala = 0;

bool olhosAbertos = true;
bool falando = false;

int falaEtapa = 0;

void desenharOlhos(bool abertos) {
  if (abertos) {
    // Olho esquerdo
    display.fillRoundRect(12, 8, 42, 38, 12, SSD1306_WHITE);
    display.fillCircle(33, 27, 8, SSD1306_BLACK);
    display.fillCircle(30, 24, 2, SSD1306_WHITE);

    // Olho direito
    display.fillRoundRect(74, 8, 42, 38, 12, SSD1306_WHITE);
    display.fillCircle(95, 27, 8, SSD1306_BLACK);
    display.fillCircle(92, 24, 2, SSD1306_WHITE);
  } else {
    // Olhos fechados
    display.drawLine(12, 29, 54, 29, SSD1306_WHITE);
    display.drawLine(74, 29, 116, 29, SSD1306_WHITE);
  }
}

void desenharSorriso() {
  display.drawLine(38, 49, 46, 55, SSD1306_WHITE);
  display.drawLine(46, 55, 56, 59, SSD1306_WHITE);
  display.drawLine(56, 59, 64, 60, SSD1306_WHITE);
  display.drawLine(64, 60, 72, 59, SSD1306_WHITE);
  display.drawLine(72, 59, 82, 55, SSD1306_WHITE);
  display.drawLine(82, 55, 90, 49, SSD1306_WHITE);
}

void desenharBocaFalando(bool aberta) {
  if (aberta) {
    display.fillRoundRect(
      48, 47, 32, 15, 7, SSD1306_WHITE
    );
    display.fillRoundRect(
      53, 50, 22, 8, 4, SSD1306_BLACK
    );
  } else {
    desenharSorriso();
  }
}

void atualizarRosto(bool olhos, bool bocaAberta) {
  display.clearDisplay();

  desenharOlhos(olhos);

  if (bocaAberta) {
    desenharBocaFalando(true);
  } else {
    desenharSorriso();
  }

  display.display();
}

void piscar() {
  Serial.println("[ANIMACAO] Piscando!");

  atualizarRosto(false, false);
  delay(180);

  atualizarRosto(true, false);
  delay(100);
}

void sorrir() {
  Serial.println("[ANIMACAO] Sorrindo!");
  atualizarRosto(true, false);
}

void falar() {
  Serial.println("[ANIMACAO] Simulando fala!");

  for (int i = 0; i < 6; i++) {
    atualizarRosto(true, true);
    delay(180);

    atualizarRosto(true, false);
    delay(150);
  }

  Serial.println("[ANIMACAO] Fala finalizada!");
}

void abrirOlhos() {
  Serial.println("[ANIMACAO] Abrindo os olhos!");
  atualizarRosto(true, false);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("==============================");
  Serial.println(" ROBO - ANIMACAO DOS OLHOS");
  Serial.println("==============================");

  Serial.println("[1] Inicializando I2C...");

  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(100000);

  Serial.println("[2] Verificando OLED...");

  Wire.beginTransmission(OLED_ADDRESS);

  if (Wire.endTransmission() != 0) {
    Serial.println("[ERRO] OLED nao encontrado!");
    Serial.println("Verifique SDA 27 e SCL 32.");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("[OK] OLED encontrado!");

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("[ERRO] Falha ao inicializar display!");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("[OK] Display inicializado!");

  abrirOlhos();
  delay(1000);

  sorrir();
  delay(1000);

  Serial.println("[OK] Robo pronto!");
}

void loop() {
  unsigned long agora = millis();

  // Pisca a cada 3 segundos
  if (agora - ultimoBlink >= 3000) {
    ultimoBlink = agora;
    piscar();
  }

  // Simula uma fala a cada 7 segundos
  if (agora - ultimaFala >= 7000) {
    ultimaFala = agora;
    falar();
  }
}

#include <LiquidCrystal.h>

// LCD
LiquidCrystal lcd(12, 11, 10, 5, 4, 3, 2);

// Pinos
int backLight    = 13;
int TEMPERATURA  = A0;
int LUMINOSIDADE = A1;
int VIBRACAO     = A2;

// Limites de segurança
const float TEMP_MAX   = 32.0;
const float TEMP_MIN   = 15.0;

const int LUZ_MAX      = 900;
const int LUZ_MIN      = 50;

const int VIB_LIMITE   = 600;

void setup() {

  pinMode(backLight, OUTPUT);
  digitalWrite(backLight, HIGH);

  lcd.begin(16, 2);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SpaceGuard");

  lcd.setCursor(0, 1);
  lcd.print("Sistema IoT");

  Serial.begin(9600);

  delay(2500);
}

void loop() {

  // =========================
  // LEITURA DOS SENSORES
  // =========================

  int vibRaw = analogRead(VIBRACAO);

  float voltage = analogRead(TEMPERATURA) * (5.0 / 1024.0);

  float temp = (voltage - 0.5) * 100.0;

  int leituraLuz = 1023 - analogRead(LUMINOSIDADE);

  // =========================
  // VERIFICACAO DE ALERTAS
  // =========================

  bool alertaTemp =
    (temp > TEMP_MAX || temp < TEMP_MIN);

  bool alertaVib =
    (vibRaw > VIB_LIMITE);

  bool alertaLuz =
    (leituraLuz > LUZ_MAX || leituraLuz < LUZ_MIN);

  bool alertaGeral =
    alertaTemp || alertaVib || alertaLuz;

  // =========================
  // LCD
  // =========================

  lcd.clear();

  if (alertaGeral) {

    lcd.setCursor(0, 0);
    lcd.print("STATUS CRITICO");

    lcd.setCursor(0, 1);

    if (alertaTemp) {

      lcd.print("Temp:");
      lcd.print(temp, 1);
      lcd.print("C");

    }
    else if (alertaVib) {

      lcd.print("Impacto:");
      lcd.print(vibRaw);

    }
    else if (alertaLuz) {

      lcd.print("Lum:");
      lcd.print(leituraLuz);

    }

  }
  else {

    lcd.setCursor(0, 0);
    lcd.print("Capsula OK");

    lcd.setCursor(0, 1);

    lcd.print("T:");
    lcd.print(temp, 1);

    lcd.print(" L:");
    lcd.print(leituraLuz);

  }

  // =========================
  // MONITOR SERIAL
  // =========================

  Serial.print("Temperatura: ");
  Serial.print(temp, 1);
  Serial.print(" C | ");

  Serial.print("Luminosidade: ");
  Serial.print(leituraLuz);
  Serial.print(" | ");

  Serial.print("Vibracao: ");
  Serial.print(vibRaw);
  Serial.print(" | ");

  Serial.print("Alerta: ");

  if (alertaGeral) {
    Serial.println("SIM");
  } else {
    Serial.println("NAO");
  }

  delay(1000);
}
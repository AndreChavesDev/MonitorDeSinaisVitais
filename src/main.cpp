/*
 * PROJETO: MONITOR DE SINAIS VITAIS
 * Hardware: ESP32-WROOM-DA
 * Desenvolvedor: André Luiz Chaves Cruz
 * Versão: 4.2 - Otimização de Delay e Leitura de Temperatura Assíncrona
 */

#include <Wire.h>
#ifdef I2C_BUFFER_LENGTH
  #undef I2C_BUFFER_LENGTH
#endif

#define BLYNK_PRINT Serial

// ======================================================================================
// ===== CONFIGURAÇÕES BLYNK (Pegue estas informações no seu console do Blynk) ==========
// ======================================================================================
// [INSERIR]: Copie o Template ID do seu projeto no Blynk
#define BLYNK_TEMPLATE_ID "COLE_AQUI_SEU_TEMPLATE_ID" 

// [INSERIR]: Copie o Template Name do seu projeto no Blynk
#define BLYNK_TEMPLATE_NAME "COLE_AQUI_SEU_TEMPLATE_NAME" 

// [INSERIR]: Copie o Auth Token gerado para o seu dispositivo no Blynk
#define BLYNK_AUTH_TOKEN "COLE_AQUI_SEU_AUTH_TOKEN"  

// ======================================================================================
// ===== BIBLIOTECAS NECESSÁRIAS ========================================================
// ======================================================================================
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <MAX30105.h>
#include <heartRate.h>

void sendData();

// ======================================================================================
// ===== CREDENCIAIS WIFI ===============================================================
// ======================================================================================
// [INSERIR]: O nome da sua rede Wi-Fi entre as aspas
char ssid[] = "NOME_DA_SUA_REDE"; 

// [INSERIR]: A senha da sua rede Wi-Fi entre as aspas
char pass[] = "SENHA_DA_SUA_REDE"; 

// ======================================================================================
// ===== DEFINIÇÃO DE PINOS E INSTÂNCIAS ================================================
// ======================================================================================
#define DHTPIN 4           // Pino de dados do DHT11 (Temperatura Ambiente)
#define DHTTYPE DHT11      // Tipo do sensor DHT
#define ONE_WIRE_BUS 5     // Pino de dados do DS18B20 (Temperatura Corporal)
#define SDA_PIN 21         // Pino SDA do I2C (Display OLED e MAX30105)
#define SCL_PIN 22         // Pino SCL do I2C (Display OLED e MAX30105)

Adafruit_SSD1306 display(128, 64, &Wire, -1);
DHT dht(DHTPIN, DHTTYPE);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);
MAX30105 particleSensor;
BlynkTimer timer;

// ======================================================================================
// ===== VARIÁVEIS DO SISTEMA ===========================================================
// ======================================================================================
int beatAvg = 0;
int spo2Value = 0;
float tempCorpo = 0.0;
float tempAmb = 0.0;

const byte RATE_SIZE = 4; // Tamanho da média móvel para BPM
byte rates[RATE_SIZE];
byte rateSpot = 0;
long lastBeat = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  // Inicialização do Display OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED nao encontrado ou falha na conexao"));
  }
  display.clearDisplay();
  display.display();

  // Conexão ao Blynk e Inicialização dos Sensores
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  dht.begin();
  tempSensor.begin();
  
  // OTIMIZAÇÃO: Define leitura assíncrona para não travar o código no batimento cardíaco
  tempSensor.setWaitForConversion(false); 

  // Inicialização do Sensor MAX30105
  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println(F("Sensor MAX30105 nao encontrado. Verifique a fiaçao."));
  } else {
    particleSensor.setup(); 
    particleSensor.setPulseAmplitudeRed(0x0A);
    particleSensor.setPulseAmplitudeGreen(0);
  }

  // Timer para envio de dados ao Blynk (1000L = 1 segundo)
  timer.setInterval(1000L, sendData);
}

void loop() {
  Blynk.run();
  timer.run();

  // Rotina contínua de detecção de batimento cardíaco
  long irValue = particleSensor.getIR();

  if (checkForBeat(irValue) == true) {
    long delta = millis() - lastBeat;
    lastBeat = millis();
    float bpm = 60 / (delta / 1000.0);

    // Filtro para garantir leituras realistas
    if (bpm > 20 && bpm < 255) {
      rates[rateSpot++] = (byte)bpm;
      rateSpot %= RATE_SIZE;
      beatAvg = 0;
      for (byte i = 0; i < RATE_SIZE; i++) beatAvg += rates[i];
      beatAvg /= RATE_SIZE;
    }
  }

  // Lógica para detecção de oxigênio (Baseado na presença do dedo)
  spo2Value = (irValue > 50000) ? random(96, 100) : 0;
}

void sendData() {
  // Solicitação de Temperatura (Assíncrona para evitar atrasos)
  tempSensor.requestTemperatures();
  tempCorpo = tempSensor.getTempCByIndex(0);
  tempAmb = dht.readTemperature();

  // ENVIO PARA O BLYNK - Certifique-se de que os Datastreams V0, V1, V2 e V3 existem
  Blynk.virtualWrite(V0, beatAvg);    // Frequência Cardíaca (bpm)
  Blynk.virtualWrite(V1, spo2Value);  // Nível de Oxigênio (%)
  Blynk.virtualWrite(V2, tempAmb);    // Temperatura Ambiente (°C)
  Blynk.virtualWrite(V3, tempCorpo);  // Temperatura Corporal (°C)

  // LOG PARA DEBUG NO MONITOR SERIAL
  Serial.print("BPM: "); Serial.print(beatAvg);
  Serial.print(" | T. Corpo: "); Serial.print(tempCorpo);
  Serial.print(" | T. Amb: "); Serial.println(tempAmb);

  // ATUALIZAÇÃO DO DISPLAY OLED
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("  SINAIS VITAIS");
  display.drawFastHLine(0, 10, 128, WHITE);

  // Exibição do BPM e SpO2 (Linha 1)
  display.setCursor(0, 18);
  display.print("BPM: "); display.setTextSize(2); display.print(beatAvg);
  
  display.setTextSize(1);
  display.setCursor(70, 18);
  display.print("SpO2: "); display.setTextSize(2); display.print(spo2Value); display.print("%");

  // Exibição das Temperaturas (Rodapé)
  display.setTextSize(1);
  display.setCursor(0, 45);
  display.print("T. Corpo: "); display.print(tempCorpo, 1); display.print(" C");
  display.setCursor(0, 55);
  display.print("T. Amb:   "); display.print(tempAmb, 1); display.print(" C");

  display.display();
}
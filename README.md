# Monitor de Sinais Vitais IoT (ESP32 + Blynk)

Este projeto consiste em um sistema de monitoramento de saúde em tempo real utilizando o microcontrolador ESP32-WROOM-DA. O dispositivo coleta dados de sensores de frequência cardíaca, oxigenação e temperatura, enviando-os para um dashboard remoto no Blynk Cloud e exibindo-os localmente em um display OLED.

## 📸 Demonstração do Projeto
![Circuito do Projeto](docs/screenshots/image.png)
*Legenda: Montagem do hardware integrando sensores e display local.*

## 📊 Orientações das Medições e Unidades
O sistema está configurado para operar com os seguintes padrões:

| Grandeza | Unidade | Sensor |
| :--- | :--- | :--- |
| **Frequência Cardíaca** | bpm (Batimentos por minuto) | MAX30105 |
| **Oxigenação (SpO2)** | % (Porcentagem) | MAX30105 |
| **Temperatura Corporal** | °C (Celsius) | DS18B20 |
| **Temperatura Ambiente** | °C (Celsius) | DHT11 |

---

## 🛠️ Pré-requisitos

### 1. IDE do Arduino
Este projeto foi desenvolvido e executado utilizando a **Arduino IDE**. Se você ainda não a possui, faça o download no link oficial:
* [Download Arduino IDE](https://www.arduino.cc/en/software)

### 2. Bibliotecas Necessárias
Para compilar o código, instale as seguintes bibliotecas através do **Gerenciador de Bibliotecas** da IDE:
- `Blynk` por Volodymyr Shymanskyy
- `Adafruit SSD1306` e `Adafruit GFX Library`
- `DHT sensor library` por Adafruit
- `DallasTemperature` por Miles Burton
- `SparkFun MAX3010x Pulse and Proximity Sensor Library`

---

## 🚀 Como Executar o Projeto (Passo a Passo)

### 1. Clonar o Repositório
Abra o terminal (ou CMD) em uma pasta de sua preferência e execute o comando abaixo para baixar o projeto:

```bash
git clone [https://github.com/SEU_USUARIO/MonitorSinaisVitais.git](https://github.com/SEU_USUARIO/MonitorSinaisVitais.git)
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 ChespiDev

#ifndef NRF_MANAGER_H
#define NRF_MANAGER_H

#include "Config.h"
#include <Arduino.h>
#include <RF24.h>
#include <SPI.h>
#include <nRF24L01.h>

/**
 * @brief Modos de operación del Emisor RF Avanzado nRF24L01+
 */
enum NrfTransmitterMode {
  NRF_MODE_IDLE = 0,         // Reposo / Receptor listo
  NRF_MODE_CW = 1,           // Onda Portadora Continua no modulada (Continuous Wave)
  NRF_MODE_PACKET = 2,       // Flujo de Tramas ESB con carga útil y dirección personalizada
  NRF_MODE_HOPPING = 3,      // Salto / Barrido Dinámico de Frecuencias (Frequency Hopping)
  NRF_MODE_BLE = 4           // Baliza de Anuncio Bluetooth Low Energy (BLE 2.4 GHz)
};

/**
 * @brief Configuración completa de emisión RF
 */
struct NrfTransmitterConfig {
  uint8_t mode = NRF_MODE_IDLE;
  uint8_t channel = 37;          // Canal base (0 - 125)
  uint8_t channelEnd = 80;       // Canal final para saltos (0 - 125)
  uint8_t hopIntervalMs = 25;    // Retardo por canal en modo salto (ms)
  uint8_t powerLevel = 3;        // 0:MIN (-18dBm), 1:LOW (-12dBm), 2:HIGH (-6dBm), 3:MAX (+20dBm con PA)
  uint8_t dataRate = 1;          // 0:250kbps, 1:1Mbps, 2:2Mbps
  uint8_t crcLength = 2;         // 0:Desactivado, 1:CRC 8-bit, 2:CRC 16-bit
  bool autoAck = false;          // Reconocimiento automático
  uint8_t txAddress[5] = {0xE7, 0xE7, 0xE7, 0xE7, 0xE7}; // Dirección de destino
  char payload[33] = "32LAB_NRF24_TEST_BEACON";          // Carga útil
  uint8_t payloadLen = 23;       // Longitud de carga útil (1 - 32 bytes)
  uint16_t packetsPerSec = 20;   // Cadencia (1-100 pps, 0 = ráfaga continua)
  uint16_t autoStopSec = 60;     // Temporizador de seguridad (0 = ilimitado)
};

/**
 * ============================================================================
 * @file NrfManager.h
 * @brief Gestor Avanzado del Transceptor de Radiofrecuencia nRF24L01+ PA/LNA (2.4 GHz)
 *
 * CARACTERÍSTICAS INTEGRALES:
 * 1. Inicialización en bus VSPI con SS=-1 y velocidad protegida a 4 MHz.
 * 2. Analizador de Espectro RF Real: Barrido de 126 canales (2400 a 2525 MHz).
 * 3. Emisor RF Totalmente Personalizable:
 *    - Portadora Continua CW (calibración y potencia de RF).
 *    - Transmisor de Paquetes ESB (tasa de datos, CRC, Auto-ACK, payload y dirección).
 *    - Barrido dinámico de frecuencias (Frequency Hopping en rango de canales).
 *    - Modulador de Baliza BLE 2.4 GHz con paquete publicitario compatible con smartphones.
 * 4. Temporizador de corte térmico para proteger el amplificador de potencia (PA).
 * ============================================================================
 */
class NrfManager {
private:
  static RF24 radio;
  static bool isInitialized;
  static bool chipDetected;
  static uint32_t totalSweepsCount;

  // Estado del Emisor RF Avanzado
  static bool isEmitting;
  static NrfTransmitterConfig config;
  static uint32_t totalPacketsSent;
  static unsigned long emissionStartTime;
  static unsigned long lastPacketTime;
  static unsigned long lastHopTime;
  static uint8_t currentHopChannel;
  static uint8_t bleCycleIdx;

  /**
   * @brief Modula y envía un paquete BLE publicitario conforme a Bluetooth 4.0/5.0
   */
  static void sendBleAdvPacket(uint8_t nrfCh, const char *advName) {
    uint8_t bleCh = 37;
    if (nrfCh == 26) bleCh = 38;
    else if (nrfCh == 80) bleCh = 39;

    radio.setChannel(nrfCh);

    // Dirección fija de acceso BLE invertida en bits: 0x8E89BED6 -> 0x71917191
    const uint8_t bleAddr[4] = {0x71, 0x91, 0x71, 0x91};
    radio.openWritingPipe(bleAddr);

    uint8_t nameLen = strlen(advName);
    if (nameLen > 14) nameLen = 14;

    uint8_t pdu[32];
    uint8_t p = 0;

    // Encabezado PDU BLE (ADV_NONCONN_IND con dirección pseudoaleatoria)
    pdu[p++] = 0x42;
    pdu[p++] = 6 + 3 + (nameLen + 2); // Longitud total

    // MAC Address BLE de prueba (6 bytes)
    pdu[p++] = 0x32; pdu[p++] = 0xDE; pdu[p++] = 0xAD;
    pdu[p++] = 0xBE; pdu[p++] = 0xEF; pdu[p++] = 0xC0;

    // AD Structure 1: Flags (General Discoverable Mode)
    pdu[p++] = 0x02;
    pdu[p++] = 0x01;
    pdu[p++] = 0x06;

    // AD Structure 2: Complete Local Name (Tipo 0x09)
    pdu[p++] = nameLen + 1;
    pdu[p++] = 0x09;
    for (uint8_t i = 0; i < nameLen; i++) {
      pdu[p++] = advName[i];
    }

    // Cálculo del CRC24 de BLE (Polinomio 0x00065B, semilla 0x555555)
    uint32_t crc = 0x555555;
    for (uint8_t i = 0; i < p; i++) {
      uint8_t b = pdu[i];
      for (uint8_t bit = 0; bit < 8; bit++) {
        uint8_t feedback = ((b ^ crc) & 0x01);
        crc >>= 1;
        if (feedback) crc ^= 0xDA6000;
        b >>= 1;
      }
    }
    pdu[p++] = (crc & 0xFF);
    pdu[p++] = ((crc >> 8) & 0xFF);
    pdu[p++] = ((crc >> 16) & 0xFF);

    // Blanqueamiento (Whitening) y reflejo de bits para modulación nRF24
    uint8_t lfsr = (bleCh | 0x40);
    for (uint8_t i = 0; i < p; i++) {
      uint8_t b = pdu[i];
      uint8_t whitened = 0;
      for (uint8_t bit = 0; bit < 8; bit++) {
        uint8_t bitVal = (b >> bit) & 1;
        uint8_t whiteBit = (lfsr & 1);
        whitened |= ((bitVal ^ whiteBit) << (7 - bit));
        uint8_t feedback = (lfsr & 1) ^ ((lfsr >> 3) & 1);
        lfsr = (lfsr >> 1) | (feedback << 6);
      }
      pdu[i] = whitened;
    }

    radio.write(pdu, p, true); // true = multicast sin ACK
  }

public:
  /**
   * @brief Inicializa los pines SPI y verifica la presencia física del chip nRF24L01+
   */
  static bool init(bool force = false) {
    if (!isInitialized || force) {
      pinMode(PIN_NRF_CSN, OUTPUT);
      digitalWrite(PIN_NRF_CSN, HIGH);
      pinMode(PIN_NRF_CE, OUTPUT);
      digitalWrite(PIN_NRF_CE, LOW);

      // Iniciar el bus VSPI asignando -1 al pin SS hardware para que RF24 maneje CSN por software
      SPI.begin(PIN_NRF_SCK, PIN_NRF_MISO, PIN_NRF_MOSI, -1);
      delay(50); // Tiempo de estabilización de la alimentación

      // Sondeo directo por SPI (Comando NOP = 0xFF para leer el byte de estado STATUS)
      digitalWrite(PIN_NRF_CSN, LOW);
      delayMicroseconds(10);
      uint8_t rawStatus = SPI.transfer(0xFF);
      digitalWrite(PIN_NRF_CSN, HIGH);

      Serial.printf("[nRF24] Sondeo SPI (CE: %d, CSN: %d, SCK: %d, MISO: %d, MOSI: %d) -> STATUS crudo: 0x%02X\n",
                    PIN_NRF_CE, PIN_NRF_CSN, PIN_NRF_SCK, PIN_NRF_MISO, PIN_NRF_MOSI, rawStatus);

      if (radio.begin(&SPI, PIN_NRF_CE, PIN_NRF_CSN)) {
        chipDetected = radio.isChipConnected();

        if (chipDetected) {
          radio.setAutoAck(false);
          radio.setDataRate(RF24_1MBPS);
          radio.setPALevel(RF24_PA_MAX);
          radio.stopListening();
          radio.powerUp();
          Serial.printf("[nRF24] ¡CONEXIÓN EXITOSA! Módulo %s detectado y operativo en VSPI.\n",
                        radio.isPVariant() ? "nRF24L01+ (PA/LNA)" : "nRF24L01");
        } else {
          Serial.printf("[nRF24] AVISO: El chip nRF24L01 respondió STATUS 0x%02X pero falló el ID de registro.\n", rawStatus);
        }
      } else {
        Serial.printf("[nRF24] Fallo en radio.begin(). Byte de prueba SPI: 0x%02X.\n", rawStatus);
        chipDetected = false;
      }
      isInitialized = true;
    }
    return chipDetected;
  }

  static bool isConnected() {
    if (!isInitialized || !chipDetected) {
      init(true);
    }
    return chipDetected && radio.isChipConnected();
  }

  /**
   * @brief Consulta el estado general del módulo en formato JSON
   */
  static String getStatusJson() {
    bool conn = isConnected();
    String chipVariant = "Desconocido";

    if (conn) {
      chipVariant = radio.isPVariant() ? "nRF24L01+ (Plus PA/LNA)" : "nRF24L01 (Standard)";
    }

    unsigned long carrierSec = isEmitting ? ((millis() - emissionStartTime) / 1000) : 0;

    String json = "{";
    json += "\"connected\":" + String(conn ? "true" : "false") + ",";
    json += "\"chipVariant\":\"" + chipVariant + "\",";
    json += "\"isInitialized\":" + String(isInitialized ? "true" : "false") + ",";
    json += "\"isCarrierActive\":" + String(isEmitting ? "true" : "false") + ",";
    json += "\"isEmitting\":" + String(isEmitting ? "true" : "false") + ",";
    json += "\"carrierChannel\":" + String(config.channel) + ",";
    json += "\"carrierFreqMhz\":" + String(2400 + config.channel) + ",";
    json += "\"carrierPowerLevel\":" + String(config.powerLevel) + ",";
    json += "\"carrierElapsedSec\":" + String(carrierSec) + ",";
    json += "\"totalSweeps\":" + String(totalSweepsCount) + ",";
    json += "\"pins\":{";
    json += "\"ce\":" + String(PIN_NRF_CE) + ",";
    json += "\"csn\":" + String(PIN_NRF_CSN) + ",";
    json += "\"sck\":" + String(PIN_NRF_SCK) + ",";
    json += "\"miso\":" + String(PIN_NRF_MISO) + ",";
    json += "\"mosi\":" + String(PIN_NRF_MOSI);
    json += "}";
    json += "}";
    return json;
  }

  /**
   * @brief Realiza un barrido espectral en los 126 canales (2400 - 2525 MHz)
   */
  static String runSpectrumSweep(int samplesPerChannel = 30) {
    if (!isConnected()) {
      return "{\"connected\":false,\"error\":\"Modulo nRF24 no conectado al bus SPI\"}";
    }

    bool wasEmitting = isEmitting;
    NrfTransmitterConfig savedConfig = config;
    if (wasEmitting) {
      stopTransmitter();
    }

    if (samplesPerChannel < 10) samplesPerChannel = 10;
    if (samplesPerChannel > 80) samplesPerChannel = 80;

    const int NUM_CHANNELS = 126;
    uint8_t hitCounts[NUM_CHANNELS] = {0};

    radio.setAutoAck(false);
    radio.disableCRC();

    unsigned long startSweep = millis();

    for (int s = 0; s < samplesPerChannel; s++) {
      for (uint8_t ch = 0; ch < NUM_CHANNELS; ch++) {
        radio.setChannel(ch);
        radio.startListening();
        delayMicroseconds(130);
        radio.stopListening();

        if (radio.testCarrier() || radio.testRPD()) {
          hitCounts[ch]++;
        }
      }
    }

    unsigned long sweepDurationMs = millis() - startSweep;
    totalSweepsCount++;

    uint8_t peakChannel = 0;
    uint8_t maxHits = 0;
    uint32_t totalHits = 0;

    for (int i = 0; i < NUM_CHANNELS; i++) {
      totalHits += hitCounts[i];
      if (hitCounts[i] > maxHits) {
        maxHits = hitCounts[i];
        peakChannel = i;
      }
    }

    int peakIntensity = (maxHits * 100) / samplesPerChannel;

    auto calcBandAvg = [&](int startCh, int endCh) -> int {
      int sum = 0, count = 0;
      for (int c = startCh; c <= endCh && c < NUM_CHANNELS; c++) {
        sum += (hitCounts[c] * 100) / samplesPerChannel;
        count++;
      }
      return count > 0 ? (sum / count) : 0;
    };

    int wifiCh1 = calcBandAvg(7, 17);
    int wifiCh6 = calcBandAvg(32, 42);
    int wifiCh11 = calcBandAvg(57, 67);

    int ble37 = (hitCounts[2] * 100) / samplesPerChannel;
    int ble38 = (hitCounts[26] * 100) / samplesPerChannel;
    int ble39 = (hitCounts[80] * 100) / samplesPerChannel;

    String json = "{";
    json += "\"connected\":true,";
    json += "\"samples\":" + String(samplesPerChannel) + ",";
    json += "\"durationMs\":" + String(sweepDurationMs) + ",";
    json += "\"peakChannel\":" + String(peakChannel) + ",";
    json += "\"peakFreqMhz\":" + String(2400 + peakChannel) + ",";
    json += "\"peakIntensity\":" + String(peakIntensity) + ",";
    json += "\"wifiInterference\":{\"ch1\":" + String(wifiCh1) + ",\"ch6\":" + String(wifiCh6) + ",\"ch11\":" + String(wifiCh11) + "},";
    json += "\"bleInterference\":{\"ch37\":" + String(ble37) + ",\"ch38\":" + String(ble38) + ",\"ch39\":" + String(ble39) + "},";
    json += "\"channels\":[";
    for (int i = 0; i < NUM_CHANNELS; i++) {
      int pct = (hitCounts[i] * 100) / samplesPerChannel;
      json += String(pct);
      if (i < NUM_CHANNELS - 1) json += ",";
    }
    json += "]}";

    if (wasEmitting) {
      startCustomTransmitter(savedConfig);
    }

    return json;
  }

  /**
   * @brief Inicia la emisión con parámetros ultra-personalizados
   */
  static bool startCustomTransmitter(const NrfTransmitterConfig &cfg) {
    if (!isConnected()) return false;

    if (isEmitting) {
      stopTransmitter();
    }

    config = cfg;
    if (config.channel > 125) config.channel = 125;
    if (config.channelEnd > 125) config.channelEnd = 125;
    if (config.channelEnd < config.channel) config.channelEnd = config.channel;
    if (config.powerLevel > 3) config.powerLevel = 3;
    if (config.dataRate > 2) config.dataRate = 1;
    if (config.crcLength > 2) config.crcLength = 2;

    rf24_pa_dbm_e pa = RF24_PA_MAX;
    switch (config.powerLevel) {
      case 0: pa = RF24_PA_MIN; break;
      case 1: pa = RF24_PA_LOW; break;
      case 2: pa = RF24_PA_HIGH; break;
      default: pa = RF24_PA_MAX; break;
    }

    rf24_datarate_e dr = RF24_1MBPS;
    switch (config.dataRate) {
      case 0: dr = RF24_250KBPS; break;
      case 2: dr = RF24_2MBPS; break;
      default: dr = RF24_1MBPS; break;
    }

    rf24_crclength_e crc = RF24_CRC_16;
    switch (config.crcLength) {
      case 0: crc = RF24_CRC_DISABLED; break;
      case 1: crc = RF24_CRC_8; break;
      default: crc = RF24_CRC_16; break;
    }

    radio.stopListening();
    radio.powerUp();

    if (config.mode == NRF_MODE_CW) {
      // 1. Portadora Continua no modulada (Continuous Wave)
      radio.startConstCarrier(pa, config.channel);
      Serial.printf("[nRF24] Portadora CW activa en Canal %d (%d MHz) | PA Nivel %d\n",
                    config.channel, 2400 + config.channel, config.powerLevel);
    } else if (config.mode == NRF_MODE_PACKET) {
      // 2. Tramas ESB con dirección y carga útil
      radio.setPALevel(pa);
      radio.setDataRate(dr);
      radio.setCRCLength(crc);
      radio.setAutoAck(config.autoAck);
      radio.setChannel(config.channel);
      radio.openWritingPipe(config.txAddress);
      radio.setPayloadSize(config.payloadLen);
      Serial.printf("[nRF24] Emisor de paquetes activo en Ch %d (%d MHz) | %s | %d pps\n",
                    config.channel, 2400 + config.channel, (config.dataRate == 0 ? "250k" : (config.dataRate == 2 ? "2M" : "1M")), config.packetsPerSec);
    } else if (config.mode == NRF_MODE_HOPPING) {
      // 3. Salto de frecuencias continuo
      radio.setPALevel(pa);
      radio.setDataRate(dr);
      radio.setCRCLength(crc);
      radio.setAutoAck(false);
      radio.openWritingPipe(config.txAddress);
      radio.setPayloadSize(config.payloadLen);
      currentHopChannel = config.channel;
      radio.setChannel(currentHopChannel);
      lastHopTime = millis();
      Serial.printf("[nRF24] Salto de frecuencias activo: Ch %d a %d (%d ms/hop)\n",
                    config.channel, config.channelEnd, config.hopIntervalMs);
    } else if (config.mode == NRF_MODE_BLE) {
      // 4. Baliza BLE 2.4 GHz
      radio.setPALevel(pa);
      radio.setDataRate(RF24_1MBPS);
      radio.disableCRC();
      radio.setAutoAck(false);
      radio.setAddressWidth(4);
      bleCycleIdx = 0;
      Serial.printf("[nRF24] Baliza BLE 2.4 GHz emitiendo nombre '%s' en canales 37, 38 y 39.\n",
                    config.payload);
    }

    isEmitting = true;
    emissionStartTime = millis();
    lastPacketTime = 0;
    totalPacketsSent = 0;
    return true;
  }

  /**
   * @brief Detiene la emisión actual y retorna el chip a modo de espera seguro
   */
  static bool stopTransmitter() {
    if (!isConnected()) return false;

    if (isEmitting) {
      if (config.mode == NRF_MODE_CW) {
        radio.stopConstCarrier();
      }
      radio.setAutoAck(false);
      radio.startListening();
      radio.stopListening();
      isEmitting = false;
      config.mode = NRF_MODE_IDLE;
      Serial.printf("[nRF24] Emisión detenida. Total paquetes/pulsos: %u\n", totalPacketsSent);
    }
    return true;
  }

  /**
   * @brief Bucle de ejecución no bloqueante (debe llamarse periódicamente en loop())
   */
  static void update() {
    if (!isEmitting) return;

    unsigned long now = millis();

    // 1. Temporizador de corte térmico y seguridad
    if (config.autoStopSec > 0 && (now - emissionStartTime >= (config.autoStopSec * 1000UL))) {
      stopTransmitter();
      Serial.println("[nRF24] Apagado automático por temporizador de seguridad.");
      return;
    }

    // 2. Modos de transmisión periódica
    if (config.mode == NRF_MODE_PACKET) {
      unsigned long interval = (config.packetsPerSec > 0) ? (1000 / config.packetsPerSec) : 1;
      if (now - lastPacketTime >= interval) {
        lastPacketTime = now;
        radio.write(config.payload, config.payloadLen, !config.autoAck);
        totalPacketsSent++;
      }
    } else if (config.mode == NRF_MODE_HOPPING) {
      if (now - lastHopTime >= config.hopIntervalMs) {
        lastHopTime = now;
        currentHopChannel++;
        if (currentHopChannel > config.channelEnd) {
          currentHopChannel = config.channel;
        }
        radio.setChannel(currentHopChannel);
        radio.write(config.payload, config.payloadLen, true);
        totalPacketsSent++;
      }
    } else if (config.mode == NRF_MODE_BLE) {
      if (now - lastPacketTime >= 35) { // Cadencia de anuncio BLE (~30 paquetes/segundo)
        lastPacketTime = now;
        const uint8_t bleChs[3] = {2, 26, 80}; // Ch 37 (2402 MHz), 38 (2426 MHz), 39 (2480 MHz)
        sendBleAdvPacket(bleChs[bleCycleIdx], config.payload);
        bleCycleIdx = (bleCycleIdx + 1) % 3;
        totalPacketsSent++;
      }
    }
  }

  /**
   * @brief Devuelve la telemetría en vivo del transmisor en formato JSON
   */
  static String getTransmitterStatusJson() {
    unsigned long now = millis();
    unsigned long elapsed = isEmitting ? ((now - emissionStartTime) / 1000) : 0;
    long remaining = (config.autoStopSec > 0 && isEmitting) ? ((long)config.autoStopSec - (long)elapsed) : -1;
    if (remaining < 0 && config.autoStopSec > 0) remaining = 0;

    String modeName = "EN REPOSO";
    if (isEmitting) {
      switch (config.mode) {
        case NRF_MODE_CW: modeName = "Onda Portadora (CW)"; break;
        case NRF_MODE_PACKET: modeName = "Flujo de Paquetes ESB"; break;
        case NRF_MODE_HOPPING: modeName = "Salto de Frecuencias (Hopping)"; break;
        case NRF_MODE_BLE: modeName = "Baliza BLE 2.4 GHz"; break;
      }
    }

    uint8_t activeCh = (config.mode == NRF_MODE_HOPPING) ? currentHopChannel : config.channel;

    String json = "{";
    json += "\"connected\":" + String(isConnected() ? "true" : "false") + ",";
    json += "\"isEmitting\":" + String(isEmitting ? "true" : "false") + ",";
    json += "\"mode\":" + String(config.mode) + ",";
    json += "\"modeName\":\"" + modeName + "\",";
    json += "\"channel\":" + String(activeCh) + ",";
    json += "\"freqMhz\":" + String(2400 + activeCh) + ",";
    json += "\"powerLevel\":" + String(config.powerLevel) + ",";
    json += "\"dataRate\":" + String(config.dataRate) + ",";
    json += "\"crc\":" + String(config.crcLength) + ",";
    json += "\"autoAck\":" + String(config.autoAck ? "true" : "false") + ",";
    json += "\"packetsSent\":" + String(totalPacketsSent) + ",";
    json += "\"elapsedSec\":" + String(elapsed) + ",";
    json += "\"autoStopSec\":" + String(config.autoStopSec) + ",";
    json += "\"remainingSec\":" + String(remaining);
    json += "}";
    return json;
  }

  // Métodos retrocompatibles
  static bool startCarrier(uint8_t channel, uint8_t powerLevel = 3) {
    NrfTransmitterConfig cfg;
    cfg.mode = NRF_MODE_CW;
    cfg.channel = channel;
    cfg.powerLevel = powerLevel;
    cfg.autoStopSec = 0;
    return startCustomTransmitter(cfg);
  }

  static bool stopCarrier() {
    return stopTransmitter();
  }

  static bool getIsCarrierActive() {
    return isEmitting;
  }
};

// Inicialización de miembros estáticos
inline RF24 NrfManager::radio(PIN_NRF_CE, PIN_NRF_CSN, 4000000);
inline bool NrfManager::isInitialized = false;
inline bool NrfManager::chipDetected = false;
inline uint32_t NrfManager::totalSweepsCount = 0;
inline bool NrfManager::isEmitting = false;
inline NrfTransmitterConfig NrfManager::config;
inline uint32_t NrfManager::totalPacketsSent = 0;
inline unsigned long NrfManager::emissionStartTime = 0;
inline unsigned long NrfManager::lastPacketTime = 0;
inline unsigned long NrfManager::lastHopTime = 0;
inline uint8_t NrfManager::currentHopChannel = 37;
inline uint8_t NrfManager::bleCycleIdx = 0;

#endif // NRF_MANAGER_H

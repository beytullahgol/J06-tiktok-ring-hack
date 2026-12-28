/*
 * ============================================================================
 *  J06 TikTok Ring Hack — ESP32 JieLi AC6323A2 (BD19) USB UBOOT Key
 * ============================================================================
 *  Enters JieLi BD19 UBOOT1.00 mode WITHOUT opening the ring case or
 *  unsoldering the battery!
 *
 *  WIRING (3-Wire Mid-Cable Splice — Case Closed, Battery Connected):
 *    Cut open the outer jacket in the middle of a USB-A to USB-C data cable:
 *      - RED / PINK (+5V)  : CUT & TAPE BOTH ENDS! (Do NOT connect +5V!)
 *      - BLACK      (GND)  : Keep straight through + splice to ESP32 GND
 *      - BLUE/GREEN (D+)   : Keep straight through + splice to ESP32 PIN_DP (A1 / GPIO3)
 *      - WHITE      (D-)   : Keep straight through + splice to ESP32 PIN_DM (A0 / GPIO4)
 *
 *    Plug the ESP32 into PC USB Port 1.
 *    Plug the spliced USB-A end into PC USB Port 2 (DIFFERENT root port!)
 *    and plug its USB-C end into the J06 Ring.
 *
 *  USAGE (Arduino Serial Monitor @ 115200 baud):
 *    1) Power OFF the J06 ring completely (long-press Power/F1 button).
 *    2) Send 'm' in Serial Monitor (starts 0x16EF UBOOT key bursts).
 *    3) Immediately press the J06 Ring Power (F1) button ONCE to wake it!
 *    4) ESP32 detects UBOOT (DP=HIGH, DM=LOW), releases D+/D- to High-Z,
 *       and Windows immediately mounts "BD19 UBOOT1.00"!
 *
 *  OPTIONAL HARD-BRICK RECOVERY (Only if ring cannot wake via F1):
 *    Connect PIN_PWR1 (A2 / GPIO1) + PIN_PWR2 (A3 / GPIO0) to PCB B+ pad
 *    (with battery disconnected) and send 'm' or 'u'.
 * ============================================================================
 */

#include <Arduino.h>
#include "driver/gpio.h"

// Default pins for Adafruit QT Py ESP32-C3 (adjust for any ESP32 / ESP32-S3)
static const int PIN_DP   = 3;  // A1 (GPIO3) -> USB D+ (Blue / Green)
static const int PIN_DM   = 4;  // A0 (GPIO4) -> USB D- (White)
static const int PIN_PWR1 = 1;  // A2 (GPIO1) -> Optional B+ power-cycle
static const int PIN_PWR2 = 0;  // A3 (GPIO0) -> Optional B+ power-cycle

static void releaseUsbLines() {
  pinMode(PIN_DP, INPUT);
  pinMode(PIN_DM, INPUT);
}

static void initPowerPins() {
  pinMode(PIN_PWR1, OUTPUT);
  pinMode(PIN_PWR2, OUTPUT);
  gpio_set_drive_capability((gpio_num_t)PIN_PWR1, GPIO_DRIVE_CAP_3);
  gpio_set_drive_capability((gpio_num_t)PIN_PWR2, GPIO_DRIVE_CAP_3);
}

static void powerOff(uint32_t ms) {
  releaseUsbLines();
  initPowerPins();
  digitalWrite(PIN_PWR1, LOW);
  digitalWrite(PIN_PWR2, LOW);
  delay(ms);
}

static void powerOn() {
  initPowerPins();
  digitalWrite(PIN_PWR1, HIGH);
  digitalWrite(PIN_PWR2, HIGH);
}

// Send JieLi 16-bit magic USB boot key (0x16EF MSB-first, DP=CLK, DM=DATA, ~50 kHz)
static void sendSingleKey(uint16_t halfBitUs) {
  pinMode(PIN_DP, OUTPUT);
  pinMode(PIN_DM, OUTPUT);

  for (uint16_t mask = 0x8000; mask != 0; mask >>= 1) {
    digitalWrite(PIN_DM, (0x16EF & mask) ? HIGH : LOW);
    digitalWrite(PIN_DP, LOW);
    delayMicroseconds(halfBitUs);
    digitalWrite(PIN_DP, HIGH);
    delayMicroseconds(halfBitUs);
  }
  releaseUsbLines();
}

// Mode 'm': Proven UBOOT trigger (works BOTH 3-wire no-open-case + F1 wake AND B+ power-cycle!)
static void runUbootTrigger() {
  Serial.println("\n[J06] Starting 0x16EF UBOOT sweep...");
  Serial.println("[J06] If battery is connected (case closed): press Ring POWER (F1) NOW!");
  const uint32_t delays[] = {
    500, 1000, 2000, 3000, 4000, 5000, 6000, 8000, 10000,
    12000, 14000, 15000, 16000, 18000, 20000, 25000, 30000
  };

  for (uint32_t d : delays) {
    powerOff(200);
    powerOn();
    delayMicroseconds(d);
    sendSingleKey(10);

    delay(100);
    pinMode(PIN_DP, INPUT_PULLDOWN);
    pinMode(PIN_DM, INPUT_PULLDOWN);
    delay(2);
    int dp = digitalRead(PIN_DP);
    int dm = digitalRead(PIN_DM);
    releaseUsbLines();

    if (dp == HIGH && dm == LOW) {
      Serial.printf("\n>>> [d=%lu us] UBOOT DETECTED! (DP=1, DM=0) <<<\n", (unsigned long)d);
      Serial.println(">>> D+/D- released (High-Z). Check Windows for 'BD19 UBOOT1.00'! <<<\n");
      return;
    }
  }
  Serial.println("[J06] Sweep finished. If Windows did not show BD19 UBOOT1.00, retry 'm'.\n");
}

// Mode 'b': Fast continuous 3-wire battery-connected sniper (10s window, stops immediately on UBOOT!)
static void runNoOpenSniper() {
  Serial.println("\n[J06] 3-Wire No-Open-Case Sniper (10s) — press Ring POWER (F1) button NOW!");
  uint32_t t0 = millis();
  while (millis() - t0 < 10000) {
    sendSingleKey(10);
    delayMicroseconds(1200);
    pinMode(PIN_DP, INPUT_PULLDOWN);
    pinMode(PIN_DM, INPUT_PULLDOWN);
    delayMicroseconds(120);
    int dp = digitalRead(PIN_DP);
    int dm = digitalRead(PIN_DM);
    releaseUsbLines();
    if (dp == HIGH && dm == LOW) {
      Serial.println("\n>>> UBOOT CAPTURED! D+/D- released to High-Z! <<<");
      Serial.println(">>> Check Windows Device Manager / Drives for 'BD19 UBOOT1.00'! <<<\n");
      return;
    }
  }
  Serial.println("[J06] Timeout (10s). Ensure Ring was OFF and +5V wire is cut.\n");
}

void setup() {
  releaseUsbLines();
  powerOff(10);
  Serial.begin(115200);
  delay(800);
  Serial.println("\n=== J06 TikTok Ring Hack — ESP32 UBOOT Key ===");
  Serial.println("Wiring: GND->GND | A1(GPIO3)->D+ | A0(GPIO4)->D- | +5V CUT!");
  Serial.println("Commands:");
  Serial.println("  m -> Proven UBOOT trigger sweep (recommended)");
  Serial.println("  b -> Fast 10s 3-wire sniper (press F1 while running)");
}

void loop() {
  static uint32_t lastBeat = 0;
  if (millis() - lastBeat > 5000) {
    lastBeat = millis();
    Serial.println("[READY] Send 'm' (sweep) or 'b' (3-wire sniper)");
  }
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'm' || c == 'M') runUbootTrigger();
    else if (c == 'b' || c == 'B') runNoOpenSniper();
  }
  delay(10);
}

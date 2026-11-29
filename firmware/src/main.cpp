/**
 * Agility Trainer reaction-pod sketch.
 *
 * Status: early stage, not yet functional.
 * This file has not been flashed or wired to a pod. Pins are placeholders
 * for a classic ESP32 dev board. The radio is not started. Sensor reads
 * are stubs. Serial letters only move an in-memory state machine so the
 * drill flow can be reviewed without hardware.
 *
 * Copyright (c) 2026 Paul Thompson
 * SPDX-License-Identifier: MIT
 */

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>

constexpr uint8_t kProtocolVersion = 0;

// Placeholder GPIO for an ESP32-WROOM dev board. Not a reviewed schematic.
// Input-only GPIO 34 has no internal pull-up; a real gate input must set
// its own level. Confirm every pin before flashing a board that uses them.
constexpr int kPinLedR = 25;
constexpr int kPinLedG = 26;
constexpr int kPinLedB = 27;
constexpr int kPinBuzzer = 14;
constexpr int kPinTouch = 4;
constexpr int kPinGateSense = 34;
constexpr int kPinGateEnable = 13;

constexpr uint32_t kStimulusTimeoutMs = 3000;

enum class DrillState : uint8_t {
  Boot = 0,
  Idle,
  Armed,
  Stimulus,
  AwaitHit,
  GateTiming,
  Complete,
  Fault,
};

enum class MessageType : uint8_t {
  Hello = 1,
  Arm = 2,
  Disarm = 3,
  Stimulus = 4,
  Hit = 5,
  Gate = 6,
  Timeout = 7,
  DrillDone = 8,
};

// Draft v0 header. Little-endian. 16 bytes. Not on the air.
struct Packet {
  uint8_t version;
  MessageType type;
  uint8_t podId;
  uint8_t seq;
  uint32_t timeMs;
  uint8_t payload[8];
} __attribute__((packed));

static_assert(sizeof(Packet) == 16, "draft packet layout changed");

struct Sense {
  bool touch;
  bool gateBroken;
  uint32_t atMs;
};

struct Pod {
  DrillState state;
  uint8_t id;
  uint8_t seq;
  uint32_t stateEnteredMs;
  uint32_t stimulusAtMs;
  bool timing;
};

Pod g{DrillState::Boot, 1, 0, 0, 0, false};

static const char* stateName(DrillState state) {
  switch (state) {
    case DrillState::Boot:
      return "boot";
    case DrillState::Idle:
      return "idle";
    case DrillState::Armed:
      return "armed";
    case DrillState::Stimulus:
      return "stimulus";
    case DrillState::AwaitHit:
      return "await_hit";
    case DrillState::GateTiming:
      return "gate_timing";
    case DrillState::Complete:
      return "complete";
    case DrillState::Fault:
      return "fault";
  }
  return "unknown";
}

static void enter(DrillState next) {
  g.state = next;
  g.stateEnteredMs = millis();
  Serial.printf("state %s at %lu ms\n", stateName(next),
                static_cast<unsigned long>(g.stateEnteredMs));
}

// TODO: drive a tested LED. Binary GPIO is a stand-in for either PWM on a
// discrete RGB LED or a WS2812-style driver. Neither has been chosen.
static void setColor(uint8_t red, uint8_t green, uint8_t blue) {
  digitalWrite(kPinLedR, red > 0 ? HIGH : LOW);
  digitalWrite(kPinLedG, green > 0 ? HIGH : LOW);
  digitalWrite(kPinLedB, blue > 0 ? HIGH : LOW);
}

// TODO: active buzzers want a level, passive buzzers want a tone. The part
// is not selected. This stub only writes the pin.
static void setBuzzer(bool on) { digitalWrite(kPinBuzzer, on ? HIGH : LOW); }

// TODO: pick a sensor and read it.
// Capacitive: touchRead(kPinTouch) plus a threshold from the bench.
// Time-of-flight: a VL53L0X-class driver on I2C, which these pins do not show.
// IR: a digital proximity pin or a break-beam on kPinGateSense.
// Until then the athlete is never "seen".
static Sense readSensors() {
  (void)kPinTouch;
  (void)kPinGateSense;
  return Sense{false, false, millis()};
}

// TODO: bring the radio up only after two boards are on the bench.
// Planned sequence, deliberately not called (Arduino-ESP32 2.x and 3.x
// also disagree on the recv callback signature):
//   WiFi.mode(WIFI_STA);
//   WiFi.disconnect();
//   esp_now_init();
//   register send and recv callbacks;
//   esp_now_add_peer(...) from a config step, not from a hardcoded MAC.
static bool espNowStart() {
  esp_now_peer_info_t peer{};
  peer.channel = 0;
  peer.encrypt = false;
  (void)peer;
  (void)WIFI_STA;
  Serial.println("ESP-NOW stub: radio not started");
  return false;
}

// TODO: esp_now_send to the hub once a peer exists. Returns false so callers
// cannot mistake a desk-check for a delivered packet.
static bool espNowSend(const Packet& packet) {
  Serial.printf("ESP-NOW stub: dropped type %u seq %u time %lu\n",
                static_cast<unsigned>(packet.type), packet.seq,
                static_cast<unsigned long>(packet.timeMs));
  return false;
}

static Packet makePacket(MessageType type, uint32_t timeMs) {
  Packet packet{};
  packet.version = kProtocolVersion;
  packet.type = type;
  packet.podId = g.id;
  packet.seq = ++g.seq;
  packet.timeMs = timeMs;
  return packet;
}

static void printHelp() {
  Serial.println("Desk-check keys, not a drill UI:");
  Serial.println("  a arm | s stimulus | h fake hit | t gate mode");
  Serial.println("  g fake beam | x fault | i idle | ? help");
}

static void applyCommand(char command) {
  switch (command) {
    case '?':
      printHelp();
      break;
    case 'a':
      if (g.state == DrillState::Idle) {
        enter(DrillState::Armed);
      }
      break;
    case 's':
      if (g.state == DrillState::Armed) {
        g.timing = true;
        enter(DrillState::Stimulus);
      }
      break;
    case 'h':
      if (g.state == DrillState::AwaitHit && g.timing) {
        const uint32_t delta = millis() - g.stimulusAtMs;
        Serial.printf(
            "desk-check hit delta %lu ms (not an athlete time)\n",
            static_cast<unsigned long>(delta));
        espNowSend(makePacket(MessageType::Hit, delta));
        enter(DrillState::Complete);
      }
      break;
    case 't':
      if (g.state == DrillState::Armed) {
        enter(DrillState::GateTiming);
      }
      break;
    case 'g':
      if (g.state == DrillState::GateTiming) {
        // TODO: a real split needs a clock plan. See docs/ARCHITECTURE.md.
        Serial.println("desk-check gate event (no split computed)");
        espNowSend(makePacket(MessageType::Gate, millis()));
        enter(DrillState::Complete);
      }
      break;
    case 'x':
      enter(DrillState::Fault);
      break;
    case 'i':
      g.timing = false;
      setColor(0, 0, 0);
      setBuzzer(false);
      enter(DrillState::Idle);
      break;
    default:
      break;
  }
}

static void step(const Sense& sense) {
  const uint32_t now = millis();
  switch (g.state) {
    case DrillState::Boot:
      setColor(0, 0, 0);
      setBuzzer(false);
      g.timing = false;
      enter(DrillState::Idle);
      break;
    case DrillState::Idle:
    case DrillState::Armed:
      // Wait for a serial command or, later, a real ARM / STIMULUS packet.
      break;
    case DrillState::Stimulus:
      setColor(0, 1, 0);
      setBuzzer(true);
      g.stimulusAtMs = now;
      enter(DrillState::AwaitHit);
      break;
    case DrillState::AwaitHit:
      setBuzzer(false);
      if (sense.touch && g.timing) {
        const uint32_t delta = now - g.stimulusAtMs;
        espNowSend(makePacket(MessageType::Hit, delta));
        enter(DrillState::Complete);
      } else if (g.timing && (now - g.stimulusAtMs) > kStimulusTimeoutMs) {
        Serial.println("desk-check timeout (no sensor is connected)");
        espNowSend(makePacket(MessageType::Timeout, kStimulusTimeoutMs));
        enter(DrillState::Complete);
      }
      break;
    case DrillState::GateTiming:
      if (sense.gateBroken) {
        espNowSend(makePacket(MessageType::Gate, now));
        enter(DrillState::Complete);
      }
      break;
    case DrillState::Complete:
      setColor(0, 0, 0);
      setBuzzer(false);
      g.timing = false;
      enter(DrillState::Idle);
      break;
    case DrillState::Fault:
      setColor(1, 0, 0);
      setBuzzer(false);
      break;
  }
}

void setup() {
  Serial.begin(115200);
  delay(50);
  Serial.println(
      "agility-trainer pod skeleton: early stage, not yet functional");
  pinMode(kPinLedR, OUTPUT);
  pinMode(kPinLedG, OUTPUT);
  pinMode(kPinLedB, OUTPUT);
  pinMode(kPinBuzzer, OUTPUT);
  pinMode(kPinGateSense, INPUT);
  pinMode(kPinGateEnable, OUTPUT);
  digitalWrite(kPinGateEnable, LOW);
  printHelp();
  const bool radioReady = espNowStart();
  (void)radioReady;
  enter(DrillState::Boot);
}

void loop() {
  // One key per pass so "a", then "s", then "h" each see the state `step`
  // settled on. A burst pasted into the monitor still works, just slower.
  if (Serial.available() > 0) {
    applyCommand(static_cast<char>(Serial.read()));
  }
  step(readSensors());
  // TODO: replace this delay with the radio and sensor work once a board
  // exists. It only keeps a desk-check from spinning.
  delay(20);
}

// SPDX-License-Identifier: MIT
#ifndef AGILITY_TRAINER_PROTOCOL_V0_H
#define AGILITY_TRAINER_PROTOCOL_V0_H

#include <stdint.h>

enum { AGILITY_PROTOCOL_VERSION = 0 };

typedef enum AgilityMessageType {
  AGILITY_MSG_HELLO = 1,
  AGILITY_MSG_ARM = 2,
  AGILITY_MSG_DISARM = 3,
  AGILITY_MSG_STIMULUS = 4,
  AGILITY_MSG_HIT = 5,
  AGILITY_MSG_GATE = 6,
  AGILITY_MSG_TIMEOUT = 7,
  AGILITY_MSG_DRILL_DONE = 8,
} AgilityMessageType;

// Draft only; the wire format is untested. See docs/ARCHITECTURE.md.
// Multi-byte fields use little-endian on the wire. Packing alone does
// not convert byte order on a big-endian host.
#pragma pack(push, 1)
typedef struct AgilityPacketV0 {
  uint8_t version;    // Offset 0, 1 byte: AGILITY_PROTOCOL_VERSION.
  uint8_t type;       // Offset 1, 1 byte: AgilityMessageType value.
  uint8_t podId;      // Offset 2, 1 byte: sender; 0 reserved for the hub.
  uint8_t seq;        // Offset 3, 1 byte: sequence, wraps at 255.
  uint32_t timeMs;    // Offset 4, 4 bytes: local ms or delta by message type.
  uint8_t payload[8]; // Offset 8, 8 bytes: type-specific; zero-fill unused bytes.
} AgilityPacketV0;
#pragma pack(pop)

#endif

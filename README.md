# Firmware Update System with Automatic Rollback (A/B Slots)

## Overview
This project simulates a production-grade embedded firmware update system using a dual-slot (A/B) architecture.  
It demonstrates how modern embedded devices safely perform OTA updates while preventing device bricking and infinite reboot loops.

The system maintains persistent metadata in simulated flash memory and automatically rolls back to the last known good firmware if a newly updated firmware fails repeatedly during boot.

---

## Key Features
- Dual firmware slots (Slot A / Slot B)
- Persistent metadata stored in flash
- Guarded firmware commit mechanism
- Boot failure detection and counting
- Automatic rollback after repeated failures
- Rollback priority over pending updates
- Protection against metadata corruption
- Negative testing (failure simulation)

---

## Why This Project Matters
Firmware updates are one of the most failure-prone parts of embedded systems.  
Incorrect update logic can permanently brick devices in the field.

This project addresses **real-world failure modes**, including:
- Infinite reboot loops
- Corrupted firmware metadata
- Incorrect rollback targets
- Unsafe update commits

The design mirrors OTA strategies used in automotive ECUs, IoT devices, routers, and industrial controllers.

---

## System Architecture

### Firmware Slots
- **Slot A** – Last known good firmware
- **Slot B** – New firmware candidate

Only one slot is active at any time.

---

### Metadata Structure
Persistent metadata stored in flash contains:
- Active firmware slot
- Pending update slot
- Last known good slot
- Firmware versions
- Boot failure counter
- Update pending flag

This metadata survives reboots and power loss.

---

### Boot Flow Logic
1. Bootloader reads metadata from flash
2. If boot failures exceed threshold → rollback to last_good
3. If update is pending → try pending slot
4. Otherwise → boot active slot

Rollback has the **highest priority**.

---

## Automatic Rollback Logic
If the active firmware fails to boot more than `MAX_BOOT_FAILS` times:
- Bootloader stops retrying the faulty firmware
- Automatically switches to `last_good` slot
- Clears update pending state
- Prevents infinite reboot loops

---

## Build & Run

### Build
```bash
make clean
make


---

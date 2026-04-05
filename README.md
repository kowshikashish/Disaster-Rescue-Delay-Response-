# Disaster-Rescue-Delay-Response-
A compact, offline sensor node that detects trapped humans using multi-sensor fusion and instantly alerts rescue teams.Sensors: Vibration , MQ-135 (CO₂ breath), Temperature (body heat) Smart Logic: Triggers only when all three conditions match → “LIFE DETECTED” Hardware: ESP32 + LED + Buzzer + Battery Cost: Just ₹1,100 – ₹1,200 per node Fully offline.

Multi-Sensor Fusion: Combines Vibration Sensor (movement), MQ-135 Gas Sensor (CO₂ from breath), and Temperature Sensor (body heat).

Intelligent Decision Logic: Only triggers when all three conditions are met:
IF vibration detected AND CO₂ level high AND temperature above ambient → LIFE DETECTED

Offline & Wireless Alerts: Works completely without internet; sends alerts to central dashboard.

Local Feedback: LED turns red + buzzer sounds on detection.

Ultra Low-Cost: Total cost per node ≈ ₹1,100 – ₹1,200 (ESP32 + sensors + battery), making mass deployment feasible.

Hardware: ESP32 microcontroller, vibration sensor, MQ-135, DS18B20 temperature sensor, LED + buzzer.

Software: Embedded C with real-time sensor fusion logic.

Proof of Concept:
We successfully demonstrated the system using a warm water bottle (body heat), surface tapping (movement), and breath near the sensor (CO₂). The node instantly triggered the LED, buzzer, and displayed “Life Detected” on the dashboard.

Impact:
This project reduces detection time, minimizes risk to rescue personnel, and makes life-saving technology affordable and scalable for India. It represents a practical, India-centric innovation that can be integrated into government disaster response frameworks.

Future Scope:
LoRa mesh networking, thermal camera integration, drone deployment, and AI-enhanced detection.

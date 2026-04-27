# IoT Sensor Project Connection Testing Information

## Hardware Setup

This project involves connecting a DHT11 temperature sensor and an LDR (Light Dependent Resistor) photoresistor to an Arduino Nano.

### Components Needed:
- Arduino Nano
- DHT11 Temperature and Humidity Sensor
- LDR (Photoresistor)
- 10kΩ resistor (for the LDR)
- Jumper wires
- Breadboard

## Step-by-Step Wiring Instructions

1. **DHT11 Sensor Connections**:
   - Connect the **VCC** pin of the DHT11 to the **5V** pin on the Arduino Nano.
   - Connect the **GND** pin of the DHT11 to the **GND** pin on the Arduino Nano.
   - Connect the **DATA** pin of the DHT11 to **D2** on the Arduino Nano.

2. **LDR Connections**:
   - Connect one end of the **LDR** to **5V** on the Arduino Nano.
   - Connect the other end of the **LDR** to one terminal of a **10kΩ resistor**. Connect the other terminal of the resistor to **GND**.
   - Connect the junction between the **LDR** and the resistor to **A0** on the Arduino Nano to read analog values.

## Connection Verification Procedures

1. **Check Power Distribution**:
   - Ensure that both sensors are receiving power from the Arduino Nano.
   - You can measure the voltage at the VCC pin of each sensor using a multimeter.

2. **Data Flow Verification**:
   - Upload the example code for the DHT11 to the Arduino IDE and open the Serial Monitor. You should see temperature and humidity data being output.
   - For the LDR, write a simple code to read the analog value from pin **A0** and print it to the Serial Monitor.

## Sensor Calibration

- For the DHT11, it is pre-calibrated; however, ensure that it is in an environment where temperature and humidity changes can be detected.
- For the LDR, you can establish a range of values to determine light intensity thresholds.

## ThingSpeak Integration Details

1. **Create a ThingSpeak Channel**:
   - Go to [ThingSpeak](https://thingspeak.com) and create a new channel. Note the API key provided.

2. **Code Integration**:
   - In your Arduino code, include libraries for WiFi and ThingSpeak.
   - Setup a connection to your WiFi network and use the channel API key to send data to ThingSpeak.
   - Use the `ThingSpeak.writeFields(channelID, APIkey)` function to update your channel with the temperature, humidity, and light intensity values.
   
   Example code snippet:
   ```cpp
   #include <DHT.h>
   #include <ThingSpeak.h>
   
   DHT dht(D2, DHT11);
   
   void setup() {
       // Initialize DHT sensor
       dht.begin();
       // Initialize ThingSpeak
       ThingSpeak.begin();
       
       // Your WiFi connection setup
   }
   
   void loop() {
       float h = dht.readHumidity();
       float t = dht.readTemperature();
       int ldrValue = analogRead(A0);
       
       // Update ThingSpeak
       ThingSpeak.setField(1, t);
       ThingSpeak.setField(2, h);
       ThingSpeak.setField(3, ldrValue);
       ThingSpeak.writeFields(channelID, APIkey);
       delay(20000);  // Update every 20 seconds
   }
   ```

This provides a complete setup for connecting a DHT11 sensor and LDR to an Arduino Nano, along with verification procedures and integration with ThingSpeak.
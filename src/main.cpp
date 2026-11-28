// I Andrew Rerecich, 000845049 verify this is my own code, no others have been used.
#include <Arduino.h>
#include <Adafruit_AHTX0.h>
#include <secrets.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <cmath>

const char *mqtt_broker = "test.mosquitto.org";
const int mqtt_broker_port = 1883;

#define PIN_LED 2
#define I2C_SDA 13
#define I2C_CLK 14
#define T "Temperature"
#define H "Humidity"
Adafruit_AHTX0 aht; // DHT-20
WiFiClient wifiClient;
PubSubClient client(wifiClient);
int startTime = 0;

void callback(char *topic, byte *payload, unsigned int length)
{
    Serial.print("Message arrived [");
    Serial.print(topic);
    Serial.print("] ");
    String message = "";
    int LED = 0;
    for (int i = 0; i < length; i++)
    {
        if (isdigit((char)payload[i]))
        {
            LED += int((char)payload[i]) * pow(10, i);
        }
        message += (char)payload[i];
        Serial.print((char)payload[i]);
    }
    Serial.println();
    Serial.println(message);
    analogWrite(PIN_LED, LED);
}

void setup()
{
    Serial.begin(115200);
    Serial.println("Andrew Rerecich 000845049");
    Wire.begin(I2C_SDA, I2C_CLK);
    if (!aht.begin())
    {
        Serial.println("No DHT-20 detected. Check wiring..");
        while (1)
            ;
    }
    Serial.println("DHT20 found!");

    Serial.printf("\nConnecting to %s ", ssid);
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println();

    client.setServer(mqtt_broker, mqtt_broker_port);
    client.setCallback(callback);
    String clientId = WiFi.macAddress(); // 88:13:BF:67:A1:00
    client.connect(clientId.c_str());
    int startTime = millis();
}

void loop()
{
    sensors_event_t humidity, temp;
    aht.getEvent(&humidity, &temp);
    int currentTime = millis();
    String tempString = String(temp.temperature);
    const char *tempChar = tempString.c_str();
    String humString = String(humidity.relative_humidity);
    const char *humChar = humString.c_str();
    if (currentTime - 5000 >= startTime)
    {
        client.publish(T, tempChar);
        Serial.print("Temperature published: ");
        Serial.println(tempChar);
        client.publish(H, humChar);
        Serial.print("Humidity published: ");
        Serial.println(humChar);
        startTime = currentTime;
    }
    client.subscribe("Light");
    client.loop();
}
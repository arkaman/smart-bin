#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "secrets.h"

// Ultrasonic Sensor Pins
#define TRIG_PIN 5
#define ECHO_PIN 18


    // Bin Configuration
    const char *BIN_ID = "BIN_01";

// Real-world calibration
const int EMPTY_DISTANCE = 35; // cm
const int FULL_DISTANCE = 5;   // cm

// Timing
const unsigned long SEND_INTERVAL = 10000;

unsigned long lastSendTime = 0;

// Smoothing
const int NUM_READINGS = 5;

// Setup
void setup()
{
    Serial.begin(115200);

    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);

    connectToWiFi();
}

// Main Loop
void loop()
{
    // Reconnect WiFi if disconnected
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi disconnected. Reconnecting...");
        connectToWiFi();
    }

    unsigned long currentMillis = millis();

    if (currentMillis - lastSendTime >= SEND_INTERVAL)
    {
        lastSendTime = currentMillis;

        float smoothedDistance = getSmoothedDistance();

        int fillPercentage =
            calculateFillPercentage(smoothedDistance);

        Serial.println("----------------------");

        Serial.print("Smoothed Distance: ");
        Serial.print(smoothedDistance);
        Serial.println(" cm");

        Serial.print("Fill Percentage: ");
        Serial.print(fillPercentage);
        Serial.println("%");

        sendBinData(fillPercentage);
    }
}

// WiFi Connection
void connectToWiFi()
{
    Serial.print("Connecting to WiFi");

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int retryCount = 0;

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");

        retryCount++;

        // Prevent infinite loop
        if (retryCount > 20)
        {
            Serial.println("\nWiFi connection failed!");
            return;
        }
    }

    Serial.println();
    Serial.println("WiFi Connected!");

    Serial.print("ESP32 IP Address: ");
    Serial.println(WiFi.localIP());
}

// Single Distance Reading
float getDistance()
{
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);

    digitalWrite(TRIG_PIN, LOW);

    // Timeout after 30ms
    long duration =
        pulseIn(ECHO_PIN, HIGH, 30000);

    // Sensor timeout handling
    if (duration == 0)
    {
        Serial.println("Sensor timeout!");

        return EMPTY_DISTANCE;
    }

    float distance = duration * 0.034 / 2;

    return distance;
}

// Smoothed Distance
float getSmoothedDistance()
{
    float total = 0;

    for (int i = 0; i < NUM_READINGS; i++)
    {
        float distance = getDistance();

        total += distance;

        delay(50);
    }

    float average = total / NUM_READINGS;

    return average;
}

// Fill Percentage
int calculateFillPercentage(float distance)
{
    int fillPercentage = map(
        distance,
        EMPTY_DISTANCE,
        FULL_DISTANCE,
        0,
        100);

    fillPercentage =
        constrain(fillPercentage, 0, 100);

    return fillPercentage;
}

// Send Data to Backend
void sendBinData(int fillPercentage)
{
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi not connected!");

        return;
    }

    HTTPClient http;

    http.begin(SERVER_URL);

    http.addHeader(
        "Content-Type",
        "application/json");

    // Create JSON payload
    StaticJsonDocument<200> doc;

    doc["bin_id"] = BIN_ID;
    doc["fill_percentage"] = fillPercentage;

    String jsonPayload;

    serializeJson(doc, jsonPayload);

    Serial.println("Sending JSON:");
    Serial.println(jsonPayload);

    int httpResponseCode =
        http.POST(jsonPayload);

    if (httpResponseCode > 0)
    {
        Serial.print("HTTP Response Code: ");
        Serial.println(httpResponseCode);

        String response = http.getString();

        Serial.println("Server Response:");
        Serial.println(response);
    }
    else
    {
        Serial.print("HTTP Error: ");
        Serial.println(httpResponseCode);
    }

    http.end();
}

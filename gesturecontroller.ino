#include <Wire.h>
#include <WiFi.h>
#include <MPU6500_WE.h>

#define MPU6500_ADDR 0x68

MPU6500_WE mpu = MPU6500_WE(MPU6500_ADDR);

// ================= WIFI =================
const char* ssid = "Anusree";
const char* password = "password123";

// ================= LAPTOP IP =================
const char* serverIP = "172.20.10.5";

const uint16_t serverPort = 5000;

WiFiClient client;

// ================= GESTURE SETTINGS =================
const float FLICK_THRESHOLD = 120.0;
const float TWIST_THRESHOLD = 180.0;
const float ZOOM_THRESHOLD = 150.0;

const unsigned long cooldown = 600;

unsigned long lastGesture = 0;

// ================= SEND COMMAND =================
void sendCommand(String cmd)
{
  if (client.connected())
  {
    client.println(cmd);

    Serial.print("Sent: ");
    Serial.println(cmd);
  }
  else
  {
    Serial.println("Server disconnected");
  }
}

// ================= WIFI CONNECT =================
void connectWiFi()
{
  if (WiFi.status() == WL_CONNECTED)
    return;

  WiFi.mode(WIFI_STA);

  WiFi.begin(ssid, password);

  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
}

// ================= SERVER CONNECT =================
void connectServer()
{
  if (client.connected())
    return;

  Serial.println("Connecting Server...");

  while (!client.connect(serverIP, serverPort))
  {
    Serial.println("Retrying...");
    delay(1000);
  }

  Serial.println("Connected to Python server!");
}

void setup()
{
  Serial.begin(115200);

  // ================= WIFI =================
  connectWiFi();

  // ================= I2C =================
  Wire.begin();

  delay(100);

  // ================= MPU6500 =================
  Serial.println("Initializing MPU6500...");

  if (!mpu.init())
  {
    Serial.println("MPU6500 FAILED");

    while (1);
  }

  Serial.println("MPU6500 Connected");

  // ================= MPU SETTINGS =================
  mpu.enableGyrDLPF();

  mpu.setGyrDLPF(MPU6500_DLPF_6);

  mpu.setSampleRateDivider(5);

  mpu.setGyrRange(MPU6500_GYRO_RANGE_500);

  // ================= SERVER =================
  connectServer();
}

void loop()
{
  connectWiFi();

  connectServer();

  xyzFloat gyro = mpu.getGyrValues();

  float gx = gyro.x;
  float gy = gyro.y;
  float gz = gyro.z;

  // ================= DEBUG =================
  Serial.print("GX: ");
  Serial.print(gx);

  Serial.print(" | GY: ");
  Serial.print(gy);

  Serial.print(" | GZ: ");
  Serial.println(gz);

  // ================= GESTURE DETECTION =================
  if (millis() - lastGesture > cooldown)
  {
    // ================= NEXT =================
    if (gy > FLICK_THRESHOLD)
    {
      sendCommand("NEXT");

      lastGesture = millis();
    }

    // ================= PREVIOUS =================
    else if (gy < -FLICK_THRESHOLD)
    {
      sendCommand("PREV");

      lastGesture = millis();
    }

    // ================= ENTER =================
    else if (abs(gz) > TWIST_THRESHOLD)
    {
      sendCommand("ENTER");

      lastGesture = millis();
    }

    // ================= ZOOM IN =================
    else if (gx > ZOOM_THRESHOLD)
    {
      sendCommand("ZOOM_IN");

      lastGesture = millis();
    }

    // ================= ZOOM OUT =================
    else if (gx < -ZOOM_THRESHOLD)
    {
      sendCommand("ZOOM_OUT");

      lastGesture = millis();
    }
  }

  delay(20);
}
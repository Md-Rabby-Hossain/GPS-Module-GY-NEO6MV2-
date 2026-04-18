#include <TinyGPS++.h>
#include <HardwareSerial.h>

TinyGPSPlus gps;
HardwareSerial SerialGPS(2);

void setup()
{
  Serial.begin(115200);
  SerialGPS.begin(9600, SERIAL_8N1, 16, 17);

  Serial.println("GPS System Starting...");
  Serial.println("Waiting for satellite fix...\n");
}

void loop()
{
  while (SerialGPS.available() > 0)
  {
    gps.encode(SerialGPS.read());
  }

  if (gps.location.isValid())
  {
    Serial.println("========== GPS STATUS ==========");

    Serial.print("📍 Location: ");
    Serial.print(gps.location.lat(), 6);
    Serial.print(", ");
    Serial.println(gps.location.lng(), 6);

    Serial.print("⛰️ Altitude: ");
    if (gps.altitude.isValid())
      Serial.print(gps.altitude.meters());
    else
      Serial.print("No data");
    Serial.println(" m");

    Serial.print("🚗 Speed: ");
    if (gps.speed.isValid())
      Serial.print(gps.speed.kmph());
    else
      Serial.print("No data");
    Serial.println(" km/h");

    Serial.print("🧭 Direction: ");
    if (gps.course.isValid())
      Serial.print(gps.course.deg());
    else
      Serial.print("No data");
    Serial.println("°");

    Serial.print("🛰️ Satellites: ");
    Serial.println(gps.satellites.value());

    Serial.print("📅 Date: ");
    if (gps.date.isValid())
    {
      Serial.print(gps.date.day());
      Serial.print("/");
      Serial.print(gps.date.month());
      Serial.print("/");
      Serial.print(gps.date.year());
    }
    else
      Serial.print("No data");

    Serial.print("\n⏰ Time (UTC): ");
    if (gps.time.isValid())
    {
      Serial.print(gps.time.hour());
      Serial.print(":");
      Serial.print(gps.time.minute());
      Serial.print(":");
      Serial.print(gps.time.second());
    }
    else
      Serial.print("No data");

    Serial.println("\n================================\n");
  }
  else
  {
    Serial.println("🔎 Searching for GPS signal...");
    delay(5000);
  }
}
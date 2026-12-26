
#include <Wire.h>
#include <math.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#include <OneWire.h>
#include <DallasTemperature.h>

// =================================
// OLED CONFIGURATION
// =================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// =================================
// MPU6050 CONFIGURATION
// =================================

Adafruit_MPU6050 mpu;

// =================================
// DS18B20 CONFIGURATION
// =================================

#define TEMP_PIN 2

OneWire oneWire(TEMP_PIN);
DallasTemperature tempSensor(&oneWire);

// =================================
// POTENTIOMETERS
// =================================

#define POT1_PIN A0
#define POT2_PIN A1

// =================================
// SENSOR STATUS
// =================================

bool oledOK = false;
bool mpuOK = false;
bool tempOK = false;

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(9600);

  Wire.begin();

  Serial.println();
  Serial.println("==============================");
  Serial.println("   WEARABLE HEALTH TRACKER");
  Serial.println("==============================");

  // OLED INITIALIZATION

  Serial.println("Checking OLED...");

  oledOK = display.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDRESS
  );

  if (oledOK) {

    Serial.println("OLED initialized successfully!");

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);

    display.println("WEARABLE HEALTH");
    display.println("TRACKER");
    display.println();
    display.println("Initializing...");
    display.display();

  } else {

    Serial.println("OLED initialization failed!");
  }

  // MPU6050 INITIALIZATION

  Serial.println("Checking MPU6050...");

  mpuOK = mpu.begin(0x68);

  if (mpuOK) {

    Serial.println("MPU6050 initialized successfully!");

    mpu.setAccelerometerRange(
      MPU6050_RANGE_8_G
    );

    mpu.setGyroRange(
      MPU6050_RANGE_500_DEG
    );

    mpu.setFilterBandwidth(
      MPU6050_BAND_21_HZ
    );

  } else {

    Serial.println("MPU6050 initialization failed!");
  }

  // DS18B20 INITIALIZATION

  Serial.println("Checking DS18B20...");

  tempSensor.begin();

  tempOK = (tempSensor.getDeviceCount() > 0);

  if (tempOK) {

    Serial.println("DS18B20 initialized successfully!");

  } else {

    Serial.println("DS18B20 not detected!");
  }

  Serial.println("==============================");

  delay(1500);
}

// =================================
// MAIN LOOP
// =================================

void loop() {

  float temperature = -127.0;

  float ax = 0;
  float ay = 0;
  float az = 0;

  float gx = 0;
  float gy = 0;
  float gz = 0;

  float acceleration = 0;

  const char* motionStatus = "UNKNOWN";

  // READ TEMPERATURE

  if (tempOK) {

    tempSensor.requestTemperatures();

    temperature = tempSensor.getTempCByIndex(0);
  }

  // READ MPU6050

  if (mpuOK) {

    sensors_event_t a, g, sensorTemp;

    mpu.getEvent(&a, &g, &sensorTemp);

    ax = a.acceleration.x;
    ay = a.acceleration.y;
    az = a.acceleration.z;

    gx = g.gyro.x;
    gy = g.gyro.y;
    gz = g.gyro.z;

    acceleration = sqrt(
      ax * ax + ay * ay + az * az
    );

    if (fabs(acceleration - 9.81) > 2.0) {

      motionStatus = "ACTIVE";

    } else {

      motionStatus = "NORMAL";
    }
  }

  // READ POTENTIOMETERS

  int pot1Value = analogRead(POT1_PIN);
  int pot2Value = analogRead(POT2_PIN);

  // SERIAL MONITOR

  Serial.println();
  Serial.println("====== HEALTH DATA ======");

  if (temperature != -127.0 &&
      temperature != 85.0) {

    Serial.print("Temperature: ");
    Serial.print(temperature, 2);
    Serial.println(" C");

  } else {

    Serial.println("Temperature: SENSOR ERROR");
  }

  if (mpuOK) {

    Serial.print("Acceleration X: ");
    Serial.println(ax, 2);

    Serial.print("Acceleration Y: ");
    Serial.println(ay, 2);

    Serial.print("Acceleration Z: ");
    Serial.println(az, 2);

    Serial.print("Gyroscope X: ");
    Serial.println(gx, 2);

    Serial.print("Gyroscope Y: ");
    Serial.println(gy, 2);

    Serial.print("Gyroscope Z: ");
    Serial.println(gz, 2);

    Serial.print("Motion: ");
    Serial.println(motionStatus);
  }

  Serial.print("Potentiometer 1: ");
  Serial.println(pot1Value);

  Serial.print("Potentiometer 2: ");
  Serial.println(pot2Value);

  Serial.println("=========================");

  // OLED DISPLAY

  if (oledOK) {

    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);

    display.println("WEARABLE HEALTH");
    display.println("---------------------");

    display.print("Temp: ");

    if (temperature != -127.0 &&
        temperature != 85.0) {

      display.print(temperature, 1);
      display.println(" C");

    } else {

      display.println("ERROR");
    }

    display.print("Motion: ");
    display.println(motionStatus);

    display.println();

    if (mpuOK) {

      display.print("X: ");
      display.println(ax, 1);

      display.print("Y: ");
      display.println(ay, 1);

      display.print("Z: ");
      display.println(az, 1);

    } else {

      display.println("MPU ERROR");
    }

    display.display();
  }

  delay(1000);
}

#define BLYNK_TEMPLATE_ID "TMPL3HIgsoUha"
#define BLYNK_TEMPLATE_NAME "Weather Monitoring System"

#include <LiquidCrystal_I2C.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

char auth[] = "xC0h5W9K7at7J3jYrRZgVLs4wYtUXfY0"; // Enter your Auth token
char ssid[] = "Tempest";              // Enter your WIFI name
char pass[] = "#myf1mily";                       // Enter your WIFI password

DHT dht(D3, DHT11); // (DHT sensor pin,sensor type)
BlynkTimer timer;

#define rain A0
#define light D0
#define LDR_THRESHOLD 600 // Change the threshold value as needed

void setup()
{
    Serial.begin(9600);
    lcd.init();
    lcd.backlight();
    pinMode(light, INPUT_PULLUP); // Change this to pinMode(light, INPUT_PULLUP); if needed

    Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);
    dht.begin();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Weather Station");
    lcd.setCursor(0, 1);
    lcd.print("Monitor");
    delay(4000);
    lcd.clear();

    // Call the functions
    timer.setInterval(1000L, DHT11sensor); // Change interval to 1000ms
    timer.setInterval(1000L, rainSensor); // Change interval to 1000ms
    timer.setInterval(1000L, LDRsensor); // Change interval to 1000ms
}

void DHT11sensor()
{
    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (isnan(h) || isnan(t))
    {
        Serial.println("Failed to read from DHT sensor!");
        return;
    }
    Blynk.virtualWrite(V0, t);
    Blynk.virtualWrite(V1, h);

    int lightValue = analogRead(light);

    // Determine weather conditions based on temperature, humidity, and LDR value
    if ( lightValue == 0) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Weather: Sunny");
    } else if (lightValue == 1023) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Weather: Cloudy");
    } 
    
    
   lcd.print(lightValue);
}

void rainSensor()
{
    int value = analogRead(rain);
    value = map(value, 0, 1024, 100, 0); 
    Blynk.virtualWrite(V2, value);

    int lightValue = analogRead(light);

    //Determine if it's raining based on LDR value
    if (value <= 25 && value>1 ) {
        lcd.setCursor(0, 1);
        lcd.print("It's drizzling");
    } else if (value > 25 ) {
        lcd.setCursor(0, 1);
        lcd.print("It's raining");
    } else {
        lcd.setCursor(0, 1);
        lcd.print("Not raining");
    }
}


void LDRsensor()
{
    int value = analogRead(light); // Read LDR sensor
    Blynk.virtualWrite(V3, value); // Send LDR value to Blynk

    // Control LED based on LDR value
    if (value > LDR_THRESHOLD) {
        digitalWrite(light, HIGH); // Turn on LED
        Blynk.virtualWrite(V5, "LDR is unblocked");
    } else {
        digitalWrite(light, LOW); // Turn off LED
        Blynk.virtualWrite(V5, "LDR is blocked");
    }
}

void loop()
{
    Blynk.run(); // Run the Blynk library
    timer.run(); // Run the Blynk timer
}


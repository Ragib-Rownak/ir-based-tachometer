#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128  
#define SCREEN_HEIGHT 32  
#define OLED_RESET -1  
#define SCREEN_ADDRESS 0x3C  

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int maxLines = 4;
int irValues[maxLines];  // Store last 5 IR readings
int lineIndex = 0;

const int ir = 16;  // IR sensor pin (adjust if needed)

void setup() {
    Serial.begin(115200);
    pinMode(ir, INPUT);  // Set IR sensor pin

    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        Serial.println("SSD1306 initialization failed!");
        for (;;);
    }

    display.clearDisplay();
    display.display();
}

void loop() {
    int irCount = ir_read();  // This function already runs for 1 minute
    displayIRCount(irCount);
}

// Function to count IR sensor triggers over 1 minute
int ir_read() {
    unsigned long prev_mili = millis();
    unsigned long current_mili = millis();
    int counter = 0;

    while (current_mili - prev_mili < 60000) {  // Count for 1 minute
        if (digitalRead(ir) == 0) {  // If IR sensor detects something
            counter++;
        }
        delay(20);
        current_mili = millis();  // Update time
    }

    return counter;
}

// Function to display IR count on OLED
void displayIRCount(int irCount) {
    if (lineIndex == 0) {
        display.clearDisplay();  // Clear screen when restarting
    }

    display.setTextSize(0.7);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, lineIndex * 8);

    display.print("RPM: ");
    display.print(irCount);

    display.display();

    lineIndex++;
    if (lineIndex >= maxLines) {
        lineIndex = 0;  // Reset after 5 readings
    }
}

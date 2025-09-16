#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

/* Pin diagram
TFT_CS   D1 (GPIO5)
TFT_DC   D2 (GPIO4)
TFT_RST  D0 (GPIO16)
TFT_SCK  D5 (GPIO14)
TFT_MOSI D7 (GPIO13)

SD_CS    D8 (GPIO15)
SD_SCK   D5 (GPIO14)
SD_MOSI  D7 (GPIO13)
SD_MISO  D6 (GPIO12)
*/

#define TFT_CS   D1
#define TFT_DC   D2
#define TFT_RST  D0
#define SD_CS    D8

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

const char *videoFile = "/badapple.bin";
const uint16_t WIDTH = 128;
const uint16_t HEIGHT = 128;
const size_t FRAME_SIZE = (WIDTH * HEIGHT) / 8;

File f;
uint8_t *buf;

void setup() {
    Serial.begin(115200);
    SPI.begin();
    
    tft.initR(INITR_BLACKTAB);
    tft.fillScreen(ST77XX_BLACK);
    
    if (!SD.begin(SD_CS)) {
        Serial.println("SD fail");
        while (1) yield();
    }
    
    f = SD.open(videoFile, FILE_READ);
    if (!f) {
        Serial.println("file missing");
        while (1) yield();
    }
    
    buf = (uint8_t*)malloc(FRAME_SIZE);
    if (!buf) {
        Serial.println("malloc fail");
        while (1) yield();
    }
}

void loop() {
    // read one frame
    int r = f.read(buf, FRAME_SIZE);
    if (r != FRAME_SIZE) {
        // reached end, restart
        f.seek(0);
        return;
    }
    
    // draw frame
    tft.drawBitmap(0, 0, buf, WIDTH, HEIGHT, ST77XX_WHITE, ST77XX_BLACK);
    
    // control speed ~30 fps
    delay(33);
}

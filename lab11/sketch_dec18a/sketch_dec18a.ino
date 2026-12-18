/*
 * Arduino_ST7789.h
 * Driver pentru afisajul IPS ST7789 (240x240) conectat prin SPI.
 *
 * Bazat pe biblioteca scrisa de Limor Fried/Ladyada pentru Adafruit Industries,
 * modificata de Ananev Ilia.
 */

#ifndef ARDUINO_ST7789_DRIVER_H
#define ARDUINO_ST7789_DRIVER_H

#include "Arduino.h"
#include "Print.h"
#include <Adafruit_GFX.h>

/* ---- Particularitati pe platforme ---- */
#if defined(__AVR__) || defined(CORE_TEENSY)
  #include <avr/pgmspace.h>
  #define USE_FAST_IO
  using RwReg = volatile uint8_t;
#elif defined(ARDUINO_STM32_FEATHER)
  #define USE_FAST_IO
  using RwReg = volatile uint32;
#elif defined(ARDUINO_FEATHER52)
  #define USE_FAST_IO
  using RwReg = volatile uint32_t;
#elif defined(ESP8266)
  #include <pgmspace.h>
#elif defined(__SAM3X8E__)
  #undef F
  #define F(string_literal) string_literal
  #include <include/pio.h>
  #define PROGMEM
  #define pgm_read_byte(addr) (*(const unsigned char *)(addr))
  #define pgm_read_word(addr) (*(const unsigned short *)(addr))
  typedef unsigned char prog_uchar;
#endif

/* ---- Dimensiuni ecran ---- */
#define ST7789_TFTWIDTH        240
#define ST7789_TFTHEIGHT       ST7789_TFTWIDTH   // ecran patrat

#define ST7789_240x240_XSTART  0
#define ST7789_240x240_YSTART  0

// marcaj in listele de comenzi: dupa comanda urmeaza o pauza
#define ST_CMD_DELAY           (1 << 7)

/* ---- Comenzi ST7789 ---- */
// sistem
#define ST7789_NOP             0x00
#define ST7789_SWRESET         (ST7789_NOP + 1)
#define ST7789_RDDID           0x04
#define ST7789_RDDST           0x09

// moduri de functionare
#define ST7789_SLPIN           0x10
#define ST7789_SLPOUT          (ST7789_SLPIN + 1)
#define ST7789_PTLON           (ST7789_SLPIN + 2)
#define ST7789_NORON           (ST7789_SLPIN + 3)

// afisare si memorie video
#define ST7789_INVOFF          0x20
#define ST7789_INVON           (ST7789_INVOFF + 1)
#define ST7789_DISPOFF         0x28
#define ST7789_DISPON          (ST7789_DISPOFF + 1)
#define ST7789_CASET           0x2A
#define ST7789_RASET           (ST7789_CASET + 1)
#define ST7789_RAMWR           (ST7789_CASET + 2)
#define ST7789_RAMRD           0x2E

// configurare
#define ST7789_PTLAR           0x30
#define ST7789_MADCTL          0x36
#define ST7789_COLMOD          0x3A

// biti din registrul MADCTL (orientare)
#define ST7789_MADCTL_MY       (1 << 7)
#define ST7789_MADCTL_MX       (1 << 6)
#define ST7789_MADCTL_MV       (1 << 5)
#define ST7789_MADCTL_ML       (1 << 4)
#define ST7789_MADCTL_RGB      0

// citire ID
#define ST7789_RDID1           0xDA
#define ST7789_RDID2           (ST7789_RDID1 + 1)
#define ST7789_RDID3           (ST7789_RDID1 + 2)
#define ST7789_RDID4           (ST7789_RDID1 + 3)

/* ---- Culori RGB565: 5 biti rosu | 6 biti verde | 5 biti albastru ---- */
#define RED       (0x1Fu << 11)
#define GREEN     (0x3Fu << 5)
#define BLUE      (0x1Fu)
#define BLACK     (0x0000u)
#define CYAN      (GREEN | BLUE)
#define MAGENTA   (RED | BLUE)
#define YELLOW    (RED | GREEN)
#define WHITE     (RED | GREEN | BLUE)

class Arduino_ST7789 : public Adafruit_GFX
{
public:
  // SPI software (pini alesi de utilizator)
  Arduino_ST7789(int8_t DC, int8_t RST, int8_t SID, int8_t SCLK, int8_t CS = -1);
  // SPI hardware
  Arduino_ST7789(int8_t DC, int8_t RST, int8_t CS = -1);

  void init(uint16_t width, uint16_t height);

  void setAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
  void pushColor(uint16_t color);
  void fillScreen(uint16_t color);
  void drawPixel(int16_t x, int16_t y, uint16_t color);
  void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
  void setRotation(uint8_t r);
  void invertDisplay(bool i);

  uint16_t Color565(uint8_t r, uint8_t g, uint8_t b);
  uint16_t color565(uint8_t r, uint8_t g, uint8_t b)
  {
    return Color565(r, g, b);
  }

protected:
  uint8_t _colstart, _rowstart, _xstart, _ystart;   // offset-uri pentru unele module

  void displayInit(const uint8_t *addr);
  void commonInit(const uint8_t *cmdList);
  void spiwrite(uint8_t);
  void writecommand(uint8_t c);
  void writedata(uint8_t d);

private:
  inline void CS_HIGH(void);
  inline void CS_LOW(void);
  inline void DC_HIGH(void);
  inline void DC_LOW(void);

  bool   _hwSPI;
  bool   _SPI9bit;
  bool   _DCbit;

  int8_t _cs, _dc, _rst, _sid, _sclk;

#ifdef USE_FAST_IO
  volatile RwReg *dataport, *clkport, *csport, *dcport;

  #if defined(__AVR__) || defined(CORE_TEENSY)
    // registre de 8 biti
    uint8_t  datapinmask, clkpinmask, cspinmask, dcpinmask;
  #else
    // registre de 32 de biti
    uint32_t datapinmask, clkpinmask, cspinmask, dcpinmask;
  #endif
#endif
};

#endif // ARDUINO_ST7789_DRIVER_H
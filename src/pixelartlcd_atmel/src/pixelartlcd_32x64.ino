/**
 * Pixel art animation onto LCD screens
 *
 * Copyright (c)2021 Hermit Retro Products <https://hermitretro.com>
 *
 */

#include <SPI.h>
#include <Wire.h>

#include <RGBmatrixPanel.h>

#define PIXELARTLCD_VERSION "1.0"

#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 32

// Most of the signal pins are configurable, but the CLK pin has some
// special constraints.  On 8-bit AVR boards it must be on PORTB...
// Pin 11 works on the Arduino Mega.  On 32-bit SAMD boards it must be
// on the same PORT as the RGB data pins (D2-D7)...
// Pin 8 works on the Adafruit Metro M0 or Arduino Zero,
// Pin A4 works on the Adafruit Metro M4 (if using the Adafruit RGB
// Matrix Shield, cut trace between CLK pads and run a wire to A4).

//#define CLK  8   // USE THIS ON ADAFRUIT METRO M0, etc.
//#define CLK A4 // USE THIS ON METRO M4 (not M0)
#define CLK 11 // USE THIS ON ARDUINO MEGA
#define OE   9
#define LAT 10
#define A   A0
#define B   A1
#define C   A2
#define D   A3

RGBmatrixPanel matrix(A, B, C, D, CLK, LAT, OE, false, 64);

#define NUM_SABREMAN_FRAMES 18
#include "images/sabreman/sabreman_0.xbm"
#include "images/sabreman/sabreman_1.xbm"
#include "images/sabreman/sabreman_2.xbm"
#include "images/sabreman/sabreman_3.xbm"
#include "images/sabreman/sabreman_4.xbm"
#include "images/sabreman/sabreman_5.xbm"
#include "images/sabreman/sabreman_5_left.xbm"
#include "images/sabreman/sabreman_5_right.xbm"

const uint8_t *sabreman_frames[] = {
	sabreman_0_bits,
	sabreman_1_bits,
	sabreman_2_bits,
	sabreman_3_bits,
	sabreman_4_bits,
	sabreman_5_bits,
	sabreman_0_bits,
	sabreman_1_bits,
	sabreman_2_bits,
	sabreman_3_bits,
	sabreman_4_bits,
	sabreman_5_left_bits,
	sabreman_0_bits,
	sabreman_1_bits,
	sabreman_2_bits,
	sabreman_3_bits,
	sabreman_4_bits,
	sabreman_5_right_bits
};

const uint16_t BLACK = matrix.Color333( 0, 0, 0 );
const uint16_t WHITE = matrix.Color333( 2, 2, 2 );

void setup() {

	Serial.begin( 9600 );
	Serial.println( "" );
	Serial.print( F("pixelartlcd V") );
	Serial.println( PIXELARTLCD_VERSION );
	Serial.println( F("(c)2021 Hermit Retro Products <https://hermitretro.com>") );

	matrix.begin();
	matrix.fillScreen( BLACK );

	// for ( int y = 0 ; y < 25 ; y++ ) {
	// 	matrix.drawPixel( y, 0, matrix.Color333( 2, 2, 2 ) );
	// }
}

void loop() {

	int xorg = (SCREEN_WIDTH - sabreman_0_width) / 2;
	int yorg = (SCREEN_HEIGHT - sabreman_0_height) / 2;

	for ( int i = 0 ; i < NUM_SABREMAN_FRAMES ; i++ ) {
		matrix.fillScreen( matrix.Color333( 0, 0, 0 ) );
		matrix.drawXBitmap( xorg, yorg,
						   sabreman_frames[i], sabreman_0_width, sabreman_0_height, WHITE );
		delay( 100 );
	}
}
#include <cstdio>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "lwip/netif.h"

#include "wifi_config.h"
#include "button.h"
#include "buzzer.h"
#include "leds.h"
#include "matrix.h"
#include "web_server.h"
#include "controller.h"

// pin assignments (GPIO numbers)
static constexpr uint PIN_BUTTON   = 16; // Pin 21 (active-low to GND)
static constexpr uint PIN_BUZZER_1 = 15; // Pin 20 (PWM7 B - Melody)
static constexpr uint PIN_BUZZER_2 = 12; // Pin 16 (PWM6 A - Harmony)
static constexpr uint PIN_CS       = 17; // Pin 22 (MAX7219 CS)
static constexpr uint PIN_SCK      = 18; // Pin 24 (SPI0 SCK)
static constexpr uint PIN_MOSI     = 19; // Pin 25 (SPI0 TX)
static constexpr uint LED_PINS[]   = {10, 11, 13, 14}; // pins 14, 15, 17, 19

int main() {
    stdio_init_all();
    sleep_ms(2500); // Give Serial Monitor time to attach

    // inputs, outputs, and controller
    Button button(PIN_BUTTON);
    Buzzer buzzer(PIN_BUZZER_1, PIN_BUZZER_2);
    MatrixDisplay matrix(spi0, PIN_SCK, PIN_MOSI, PIN_CS);
    HolidayLeds leds(LED_PINS, sizeof(LED_PINS) / sizeof(LED_PINS[0]));
    WebServer server;

    MusicBoxController controller(button, server, buzzer, matrix, leds);
    controller.init();

    if (cyw43_arch_init_with_country(CYW43_COUNTRY_USA)) {
        printf("CYW43 init failed\n");
        return 1;
    }

    cyw43_arch_enable_sta_mode();
    printf("Connecting to '%s'...\n", WIFI_SSID);

    int err = cyw43_arch_wifi_connect_timeout_ms(
        WIFI_SSID, WIFI_PASSWORD, CYW43_AUTH_WPA2_MIXED_PSK, WIFI_TIMEOUT_MS);

    if (err == 0) {
        printf("Connected! Open http://%s\n",
               ip4addr_ntoa(netif_ip4_addr(netif_list)));
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
    } else {
        int status = cyw43_tcpip_link_status(&cyw43_state, CYW43_ITF_STA);
        printf("STA failed (err=%d, link_status=%d). Enabling fallback AP: %s\n",
               err, status, AP_SSID);
        cyw43_arch_enable_ap_mode(AP_SSID, AP_PASSWORD, CYW43_AUTH_WPA2_AES_PSK);
    }

    if (!server.start(80)) {
        printf("Failed to start web server\n");
        return 1;
    }

    while (true) {
        controller.update();
        sleep_ms(5);
    }
}

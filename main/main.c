#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "esp_system.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"

#include "nvs_flash.h"

#include "wifi_provisioning/manager.h"
#include "wifi_provisioning/scheme_ble.h"

static const char *TAG = "BLE_PROV";

/* ---------- Wi-Fi Event Handler ---------- */
static void wifi_event_handler(void *arg,
                               esp_event_base_t event_base,
                               int32_t event_id,
                               void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    }

    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        ESP_LOGI(TAG, "Wi-Fi disconnected, retrying...");
        esp_wifi_connect();
    }

    if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
        ESP_LOGI(TAG, "Connected! IP Address: " IPSTR,
                 IP2STR(&event->ip_info.ip));
    }
}

/* ---------- Provisioning Event Handler ---------- */
static void prov_event_handler(void *arg,
                               esp_event_base_t event_base,
                               int32_t event_id,
                               void *event_data)
{
    if (event_base == WIFI_PROV_EVENT) {

        switch (event_id) {

        case WIFI_PROV_START:
            ESP_LOGI(TAG, "Provisioning started");
            break;

        case WIFI_PROV_CRED_RECV: {
            wifi_sta_config_t *wifi_sta_cfg = (wifi_sta_config_t *)event_data;
            ESP_LOGI(TAG, "Received Wi-Fi credentials:");
            ESP_LOGI(TAG, "SSID: %s", (const char *)wifi_sta_cfg->ssid);
            break;
        }

        case WIFI_PROV_CRED_SUCCESS:
            ESP_LOGI(TAG, "Wi-Fi credentials applied successfully");
            break;

        case WIFI_PROV_END:
            ESP_LOGI(TAG, "Provisioning finished (App Step-3 will complete)");

            /* IMPORTANT:
             * Give the mobile app time to read final status
             */
            vTaskDelay(pdMS_TO_TICKS(3000));

            wifi_prov_mgr_deinit();
            ESP_LOGI(TAG, "Provisioning manager deinitialized");
            break;

        default:
            break;
        }
    }
}

/* ---------- app_main ---------- */
void app_main(void)
{
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    /* Create default Wi-Fi STA */
    esp_netif_create_default_wifi_sta();

    /* Register Wi-Fi & IP events */
    ESP_ERROR_CHECK(
        esp_event_handler_register(
            WIFI_EVENT,
            ESP_EVENT_ANY_ID,
            wifi_event_handler,
            NULL));

    ESP_ERROR_CHECK(
        esp_event_handler_register(
            IP_EVENT,
            IP_EVENT_STA_GOT_IP,
            wifi_event_handler,
            NULL));

    /* Register provisioning events */
    ESP_ERROR_CHECK(
        esp_event_handler_register(
            WIFI_PROV_EVENT,
            ESP_EVENT_ANY_ID,
            prov_event_handler,
            NULL));

    /* Initialize Wi-Fi */
    wifi_init_config_t wifi_cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&wifi_cfg));

    /* ---------- Provisioning Manager ---------- */
    wifi_prov_mgr_config_t prov_cfg = {
        .scheme = wifi_prov_scheme_ble,
        .scheme_event_handler = WIFI_PROV_SCHEME_BLE_EVENT_HANDLER_FREE_BT
    };

    ESP_ERROR_CHECK(wifi_prov_mgr_init(prov_cfg));

    bool provisioned = false;
    ESP_ERROR_CHECK(wifi_prov_mgr_is_provisioned(&provisioned));

    if (!provisioned) {

        ESP_LOGI(TAG, "Starting BLE provisioning");

        ESP_ERROR_CHECK(
            wifi_prov_mgr_start_provisioning(
                WIFI_PROV_SECURITY_1,   // Security
                "abcd1234",             // Proof of Possession
                "ESP32_BLE_PROV",       // BLE device name
                NULL                    // Service key (unused for BLE)
            )
        );

    } else {
        ESP_LOGI(TAG, "Already provisioned, starting Wi-Fi");
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
        ESP_ERROR_CHECK(esp_wifi_start());
    }
}

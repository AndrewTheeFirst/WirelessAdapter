#include <zephyr/kernel.h>
#include <esp_wifi.h>
#include <esp_now.h>
#include "interface.h"

#ifndef MAX_TX_POWER
    #define MAX_TX_POWER 48
#endif

esp_now_peer_info_t peer_info;

void espnow_pair(uint8_t* arg, size_t size){
    peer_info.channel = 0;
    peer_info.ifidx = WIFI_IF_STA;
    peer_info.encrypt = false;

    memcpy(peer_info.peer_addr, arg, size);

	esp_err_t rc = esp_now_add_peer(&peer_info);

	if (rc != ESP_OK) {
		LOG_ERR("esp_now_add_peer failed: 0x%x", rc);
		return -EIO;
	}
    esp_now_rate_config_t rate_cfg = {
        .phymode = WIFI_PHY_MODE_HT20,
        .rate    = WIFI_PHY_RATE_MCS7_SGI,
        .ersu    = false,
        .dcm     = false,
    };
    esp_now_set_peer_rate_config(peer_info.peer_addr, &rate_cfg);
}

esp_err_t espnow_send_data(const uint8_t *data, size_t size){
    return esp_now_send(peer_info.peer_addr, data, size);
}

int init_espnow_interface(void){
	wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
	wifi_mode_t cur_mode;
	esp_err_t rc;

	rc = esp_wifi_get_mode(&cur_mode);
	if (rc == ESP_ERR_WIFI_NOT_INIT) {
		rc = esp_wifi_init(&cfg);
		if (rc != ESP_OK) {
			LOG_ERR("esp_wifi_init failed: 0x%x", rc);
			return -EIO;
		}
	}
	rc = esp_wifi_set_storage(WIFI_STORAGE_RAM);
	if (rc != ESP_OK) {
		LOG_ERR("esp_wifi_set_storage failed: 0x%x", rc);
		return -EIO;
	}
	rc = esp_wifi_set_mode(ESP32_WIFI_MODE_STA);
	if (rc != ESP_OK) {
		LOG_ERR("esp_wifi_set_mode failed: 0x%x", rc);
		return -EIO;
	}
	rc = esp_wifi_start();
	if (rc != ESP_OK) {
		LOG_ERR("esp_wifi_start failed: 0x%x", rc);
		return -EIO;
	}
	rc = esp_wifi_set_protocol(WIFI_IF_STA, WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N);;
	if (rc != ESP_OK) {
		LOG_ERR("esp_wifi_set_protocol failed: 0x%x", rc);
		return -EIO;
	}
	rc = esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW20);
	if (rc != ESP_OK) {
		LOG_ERR("esp_wifi_set_bandwidth failed: 0x%x", rc);
		return -EIO;
	}
	rc = esp_wifi_set_max_tx_power(MAX_TX_POWER);
	if (rc != ESP_OK) {
		LOG_ERR("esp_wifi_set_max_tx_power failed: 0x%x", rc);
		return -EIO;
	}
#ifdef DISABLE_POWER_SAVE
    esp_wifi_set_ps(WIFI_PS_NONE);
#endif
    wireless_intf.pair      = espnow_pair;
    wireless_intf.send_data = espnow_send_data;
    wireless_intf.start     = 0;
    wireless_intf.stop      = 0;
}


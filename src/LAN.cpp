/*
 snippet & description how to get LAN8720 proper working on KC868_A16 with platformio
 Important is to define an older ESP-IDF version in platformio.ini. i have best results with version 4.4.0, the latest arduino core 2 release
 Todo this add this entry to your Platfomio.ini
 platform = espressif32@4.4.0
 With ESP-IDF > 5 i get no proper result and/or fast dropped connections. Hope it helps.
*/

// Important to be defined BEFORE including ETH.h for ETH.begin() to work.
// Example RMII LAN8720 (Olimex, etc.)
#include "rex.h"
#if HAS_LAN8270 == 1
#if BUILD_SYS == SYS_ETH01

#define ETH_PHY_TYPE ETH_PHY_LAN8720
#define ETH_PHY_ADDR 1
#define ETH_PHY_MDC 23
#define ETH_PHY_MDIO 18
#define ETH_PHY_POWER -1
#define ETH_POWER_PIN 16
#define ETH_CLK_MODE ETH_CLOCK_GPIO0_IN

#else
#define ETH_PHY_TYPE ETH_PHY_LAN8720
#define ETH_PHY_ADDR 0
#define ETH_PHY_MDC 23
#define ETH_PHY_MDIO 18
#define ETH_PHY_POWER -1
#define ETH_POWER_PIN -1
#define ETH_CLK_MODE ETH_CLOCK_GPIO17_OUT
#endif

// #include <Network.h>
#include <ETH.h>
#include <WiFi.h>

// look in eth0.cpp for defs
// Local IP Settings for LAN8720 must be done here
/*
IPAddress myIP(192, 168, 2, 48);
// Set your Gateway IP address
IPAddress gateway(192, 168, 2, 2);

IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(192,168,2,2);   //optional*/
IPAddress secondaryDNS(8, 8, 8, 8);
// #include <ETH.h>

// WARNING: onEvent is called from a separate FreeRTOS task (thread)!
void onEvent(arduino_event_id_t event)
{
  switch (event)
  {
  case ARDUINO_EVENT_ETH_START:
    RexPrintfln((char *) "ETH Started");
    // The hostname must be set after the interface is started, but needs
    // to be set before DHCP, so set it from the event handler thread.
    ETH.setHostname("esp32-ethernet");
    break;
  case ARDUINO_EVENT_ETH_CONNECTED:
    RexPrintfln((char *) "ETH Connected");
    break;
  case ARDUINO_EVENT_ETH_GOT_IP:
    RexPrintfln((char *) "ETH Got IP");
    eth_connected = true;
    break;

  case ARDUINO_EVENT_ETH_DISCONNECTED:
    RexPrintfln((char *) "ETH Disconnected");
    eth_connected = false;
    break;
  case ARDUINO_EVENT_ETH_STOP:
    RexPrintfln((char *) "ETH Stopped");
    eth_connected = false;
    break;
  default:
    break;
  }
}

void testClient(const char *host, uint16_t port)
{
  RexPrintf((char *) "\nconnecting to ");
  RexPrintfln(host);

  WiFiClient client;
  if (!client.connect(host, port))
  {
    RexPrintfln((char *) "connection failed");
    return;
  }
  client.printf("GET / HTTP/1.1\r\nHost: %s\r\n\r\n", host);
  while (client.connected() && !client.available())
    ;
  while (client.available())
  {
    Serial.write(client.read());
  }

  RexPrintfln((char *) "closing connection\n");
  client.stop();
}

void lan8720_setup()
{
  // Serial.begin(115200);
  RexPrintfln((char *) "\nLAN Setup");
  WiFi.onEvent(onEvent);
#if BUILD_SYS == SYS_ETH01
  ETH.begin(ETH_PHY_ADDR, ETH_POWER_PIN);
#else
  ETH.begin(ETH_PHY_ADDR, ETH_POWER_PIN, ETH_PHY_MDC, ETH_PHY_MDIO, ETH_PHY_TYPE, ETH_CLK_MODE); // Enable ETH
#endif
  if (myIP[0] != 0)
  {
    ETH.config(myIP, myGW, mySN, myDNS, secondaryDNS);
  }
  else
    bitSet64(ext_station_config, CONFIG_LAN_DHCP);
  delay(200);
  int xy = 0;
  while (!eth_connected && xy++ < 2000)
  {
    delay(1);
  }
  // if(!eth_connected && )
  RexPrintfln((char *) "Connected");
  RexPrintf((char *) "IP Address:");
  RexPrintfln(ETH.localIP());
  if (bitRead64(ext_station_config, CONFIG_LAN_DHCP))
  {
    myIP = ETH.localIP();
    mySN = ETH.subnetMask();
    myGW = ETH.gatewayIP();
    myDNS = ETH.dnsIP();
  }
}

void lan_loop()
{
  if (eth_connected)
  {
    testClient("google.com", 80);
  }
  delay(10000);
}

#endif

#if BUILD_SYS == SYS_P4_DEV

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include "esp_log.h"
#include "esp_err.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "driver/gpio.h"

#include "user_ethernet.h"
#include "nvs_flash.h"

#include "esp_http_server.h"
#define ERROR_MSG_MAX_LEN 256
static char error_message[ERROR_MSG_MAX_LEN] = "Unknown error";

static esp_err_t error_handler(httpd_req_t *req);
httpd_handle_t start_webserver(void);

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include "esp_log.h"
#include "esp_err.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "driver/gpio.h"

#include "esp_eth.h"
#include "esp_system.h"
#include "esp_eth_driver.h"
#include "esp_check.h"
#include "esp_mac.h"
#include "esp_event.h"
#include "esp_netif.h"

#include "lwip/ip4_addr.h"
#include "lwip/err.h"
#include "lwip/sys.h"

#include "user_ethernet.h"

// Event groups bits for ethernet
#define ETHERNET_CONNECTED_BIT BIT0
#define ETHERNET_FAIL_BIT BIT1

static EventGroupHandle_t s_eth_event_group;
static const char *TAG = "Ethernet";

// ---------
static void eth_event_handler(void *, esp_event_base_t, int32_t, void *);
static void got_ip_event_handler(void *, esp_event_base_t, int32_t, void *);
static esp_eth_handle_t eth_init_internal(esp_eth_mac_t **, esp_eth_phy_t **);

static void eth_event_handler(void *arg, esp_event_base_t event_base,
                              int32_t event_id, void *event_data)
{
  // Store device MAC address
  uint8_t mac_addr[6] = {0};

  // we can get the ethernet driver handle from event data
  esp_eth_handle_t eth_handle = *(esp_eth_handle_t *)event_data;

  switch (event_id)
  {
  case ETHERNET_EVENT_CONNECTED: // Ethernet got a valid link
    esp_eth_ioctl(eth_handle, ETH_CMD_G_MAC_ADDR, mac_addr);
    ESP_LOGI(__func__, "Ethernet Link Up"); // Ethernet got a valid link
    printf("Ethernet MAC Addr %02x:%02x:%02x:%02x:%02x:%02x\n",
           mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

    break;
  case ETHERNET_EVENT_DISCONNECTED: // Ethernet lost the link
    ESP_LOGW(__func__, "Ethernet link down");

    // Change the ethernet connection status
    xEventGroupClearBits(s_eth_event_group, ETHERNET_CONNECTED_BIT);
    xEventGroupSetBits(s_eth_event_group, ETHERNET_FAIL_BIT);
    break;
  case ETHERNET_EVENT_START: // Ethernet driver start
    ESP_LOGI(__func__, "Ethernet driver start");
    break;
  case ETHERNET_EVENT_STOP: // Ethernet driver stop
    ESP_LOGI(__func__, "Ethernet driver stop");
    break;
  default:
    ESP_LOGW(__func__, "Ethernet unrecognized event");
    break;
  }
}

static void got_ip_event_handler(void *arg, esp_event_base_t event_base,
                                 int32_t event_id, void *event_data)
{
  ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
  const esp_netif_ip_info_t *ip_info = &(event->ip_info);
  printf("=================================\n");
  printf("Ethernet got IP Address\n");
  printf("IP: " IPSTR "\n", IP2STR(&ip_info->ip));
  printf("Net Mask: " IPSTR "\n", IP2STR(&(ip_info->netmask)));
  printf("Gateway: " IPSTR "\n", IP2STR(&ip_info->gw));
  printf("=================================\n");

  // Change the ethernet connection status
  xEventGroupClearBits(s_eth_event_group, ETHERNET_FAIL_BIT);
  xEventGroupSetBits(s_eth_event_group, ETHERNET_CONNECTED_BIT);
}

/**
 * @brief Internal ESP32 Ethernet initialization
 *
 * @param[out] mac_out optionally returns Ethernet MAC object
 * @param[out] phy_out optionally returns Ethernet PHY object
 * @return
 *          - esp_eth_handle_t if init succeeded
 *          - NULL if init failed
 */
static esp_eth_handle_t eth_init_internal(esp_eth_mac_t **mac_out, esp_eth_phy_t **phy_out)
{
  // Init common MAC and PHY configs to default
  eth_mac_config_t mac_config = ETH_MAC_DEFAULT_CONFIG();
  // mac_config.sw_reset_timeout_ms = 1000; // According to Arduino eth library
  eth_phy_config_t phy_config = ETH_PHY_DEFAULT_CONFIG();

  // Update PHY config based on board specific configuration
  phy_config.phy_addr = ETH_PHY_ADDR;
  phy_config.reset_gpio_num = ETH_PHY_RST_GPIO;

  // Init vendor specific MAC config to default
  eth_esp32_emac_config_t esp32_emac_config = ETH_ESP32_EMAC_DEFAULT_CONFIG();

  // Update vendor specific MAC config based on board configuration
  esp32_emac_config.interface = EMAC_DATA_INTERFACE_RMII; // Reduced Media-Independent Interface (RMII)
  // esp32_emac_config.clock_config.rmii.clock_mode = EMAC_CLK_EXT_IN;   // Esternal clock
  // esp32_emac_config.clock_config.rmii.clock_gpio = EMAC_CLK_IN_GPIO;  // Emac clock input on GPIO0
  esp32_emac_config.smi_gpio.mdc_num = ETH_MDC_GPIO;
  esp32_emac_config.smi_gpio.mdio_num = ETH_MDIO_GPIO;

  // Create new ESP32 Ethernet MAC instance
  esp_eth_mac_t *mac = esp_eth_mac_new_esp32(&esp32_emac_config, &mac_config);
  // Create new PHY instance based on board configuration
  esp_eth_phy_t *phy = esp_eth_phy_new_ip101(&phy_config);

  // Init Ethernet driver to default and install it
  esp_eth_handle_t eth_handle = NULL;
  esp_eth_config_t config = ETH_DEFAULT_CONFIG(mac, phy);

  if (esp_eth_driver_install(&config, &eth_handle) == ESP_OK)
  {
    if (mac_out != NULL)
      *mac_out = mac;
    if (phy_out != NULL)
      *phy_out = phy;
  }
  else
  {
    ESP_LOGE(TAG, "Ethernet driver install failed");
    if (eth_handle != NULL)
      esp_eth_driver_uninstall(eth_handle);
    if (mac != NULL)
      mac->del(mac);
    if (phy != NULL)
      phy->del(phy);
    eth_handle = NULL;
  }

  return eth_handle;
}

// Ethernet driver initialization
esp_err_t eth_init(esp_eth_handle_t *eth_handle_out)
{
  s_eth_event_group = xEventGroupCreate(); // create eventgroup to check connection status
  esp_err_t ret = ESP_OK;
  esp_eth_handle_t *eth_handle = NULL;

  // ESP_GOTO_ON_FALSE(eth_handle_out != NULL, ESP_ERR_INVALID_ARG, err,
  //     TAG, "invalid arguments: initialized handles array or number of interfaces");

  eth_handle = (esp_eth_handle_t *)calloc(1, sizeof(esp_eth_handle_t));
  // ESP_GOTO_ON_FALSE(eth_handle != NULL, ESP_ERR_NO_MEM, err, TAG, "no memory");

  eth_handle = (esp_eth_handle_t *)eth_init_internal(NULL, NULL);
  // ESP_GOTO_ON_FALSE(eth_handle != NULL,
  //     ESP_FAIL, err, TAG, "Ethernet internal initialization failure");
  esp_netif_init();
  esp_event_loop_create_default();

  esp_netif_config_t cfg = ESP_NETIF_DEFAULT_ETH();
  esp_netif_t *eth_netif = esp_netif_new(&cfg);
  esp_netif_set_hostname(eth_netif, USER_ETH_HOSTNAME);

#if STATIC_IP /* STATIC_IP */
  ESP_GOTO_ON_ERROR(esp_netif_dhcpc_stop(eth_netif),
                    err, TAG, "Failed to stop dhcp client");

  esp_netif_ip_info_t info_t;
  memset(&info_t, 0, sizeof(esp_netif_ip_info_t));
  ipaddr_aton((const char *)S_IP, &info_t.ip.addr);
  ipaddr_aton((const char *)GATEWAY, &info_t.gw.addr);
  ipaddr_aton((const char *)NETMASK, &info_t.netmask.addr);

  ESP_GOTO_ON_ERROR(esp_netif_set_ip_info(eth_netif, &info_t),
                    err, TAG, "Failed to set ip info");
#endif
  esp_netif_attach(eth_netif, esp_eth_new_netif_glue(eth_handle));

  esp_event_handler_register(ETH_EVENT, ESP_EVENT_ANY_ID, &eth_event_handler, NULL);

  esp_event_handler_register(IP_EVENT, IP_EVENT_ETH_GOT_IP, &got_ip_event_handler, NULL);
  esp_eth_start(eth_handle);

  /*
   * Wait until the connection is stabilished (WIFI_CONNECTED_BIT) or
   * connection failure for the maximum number o re-tries (WIFI_FAIL_BIT)
   */
  EventBits_t bits = xEventGroupWaitBits(s_eth_event_group,
                                         ETHERNET_CONNECTED_BIT | ETHERNET_FAIL_BIT,
                                         pdFALSE,
                                         pdFALSE,
                                         portMAX_DELAY);

  *eth_handle_out = eth_handle;
  return ret;
}

// Ethernet driver deinitialization
esp_err_t eth_deinit(esp_eth_handle_t *eth_handles)
{
  ESP_RETURN_ON_FALSE(eth_handles != NULL, ESP_ERR_INVALID_ARG,
                      TAG, "array of Ethernet handles cannot be NULL");
  esp_eth_mac_t *mac = NULL;
  esp_eth_phy_t *phy = NULL;
  esp_eth_get_mac_instance(eth_handles, &mac);
  esp_eth_get_phy_instance(eth_handles, &phy);
  ESP_RETURN_ON_ERROR(esp_eth_driver_uninstall(eth_handles), TAG,
                      "Ethernet %p uninstall failed", eth_handles);
  if (mac != NULL)
    mac->del(mac);
  if (phy != NULL)
    phy->del(phy);

  free(eth_handles);
  return ESP_OK;
}

// ------------------------------------------------------
// Check for Ethernet connection status
bool user_eth_con_status(void)
{
  EventBits_t bits = xEventGroupGetBits(s_eth_event_group);
  if (bits & ETHERNET_CONNECTED_BIT)
    return true;
  else
    return false;
}
void start_lan(void)
{
  esp_err_t err = ESP_OK;
  esp_eth_handle_t eth_handle;

  // NVS initialization
  err = nvs_flash_init();
  if (err == ESP_ERR_NVS_NO_FREE_PAGES ||
      err == ESP_ERR_NVS_NEW_VERSION_FOUND)
  {
    ESP_ERROR_CHECK(nvs_flash_erase());
    err = nvs_flash_init();
  }
  if (err != ESP_OK)
    ESP_LOGE(TAG, "%s", esp_err_to_name(err));

  eth_init(&eth_handle);
  // start_webserver();

  vTaskDelay(pdMS_TO_TICKS(100));
}

static esp_err_t error_handler(httpd_req_t *req)
{
  char buffer[1024];
  int len = snprintf(buffer, sizeof(buffer),
                     "<!DOCTYPE html>"
                     "<html>"
                     "<head>"
                     "<meta charset='utf-8'>"
                     "<title>Erro no Sistema</title>"
                     "<style>"
                     "body { font-family: Arial, sans-serif; background:#fff3f3; color:#a33;"
                     "display:flex; justify-content:center; align-items:center;"
                     "height:100vh; text-align:center; }"
                     ".box { border:2px solid #a33; padding:20px; border-radius:8px;"
                     "background:#fff; max-width:500px; }"
                     "h1 { margin:0 0 10px 0; font-size:24px; }"
                     "p { margin:0; font-size:16px; white-space:pre-wrap; }"
                     "</style>"
                     "</head>"
                     "<body>"
                     "<div class='box'>"
                     "<h1>System failure</h1>"
                     "<p>%s</p>"
                     "</div>"
                     "</body>"
                     "</html>",
                     error_message);

  httpd_resp_set_type(req, "text/html");
  httpd_resp_send(req, buffer, len);
  return ESP_OK;
}

httpd_handle_t start_webserver(void)
{
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  httpd_handle_t server = NULL;

  httpd_start(&server, &config);
  httpd_uri_t uri_error =
      {
          .uri = "/", .method = HTTP_GET, .handler = error_handler};
  httpd_register_uri_handler(server, &uri_error);

  return server;
}

void P4_network_init()
{
  start_lan();
  // start_webserver();
}
#endif
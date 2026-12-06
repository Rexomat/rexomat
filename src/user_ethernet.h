
#ifndef USER_ETHERNET_H
#define USER_ETHERNET_H


#include <stdbool.h>
#include "esp_err.h"
#include "esp_eth.h"

#define ETH_PHY_IP101   "IP101"
#define ETH_PHY_ADDR     1

#define ETH_OSC_IN          GPIO_NUM_50
#define ETH_MDC_GPIO        GPIO_NUM_31  // Management Data clock
#define ETH_MDIO_GPIO       GPIO_NUM_52  // Management Data Input/output
#define ETH_PHY_RST_GPIO    GPIO_NUM_51  // Reset pin 
#define ETH_RMII_TX_EN      GPIO_NUM_49 
#define ETH_RMII_TX0        GPIO_NUM_34
#define ETH_RMII_RX0        GPIO_NUM_29
#define ETH_RMII_TX1        GPIO_NUM_35
#define ETH_RMII_RX1        GPIO_NUM_30
#define ETH_RMII_CRS_DV     GPIO_NUM_28


#define USER_ETH_HOSTNAME "ESP32P4-RELAY"

#define STATIC_IP               0 // Change for 1 to use static IP configuration 
#if STATIC_IP
    #define S_IP        "192.168.1.5"     
    #define GATEWAY     "192.168.1.1"    
    #define NETMASK     "255.255.255.0"
#endif /* STATIC_IP */


esp_err_t eth_init(esp_eth_handle_t*);
esp_err_t eth_deinit(esp_eth_handle_t*);
bool user_eth_con_status(void);

#endif